// Scales v60: scale quantization and chords, adapted from the MIT-licensed OP-XY Scales player.
#include "build_r3_card.h"
extern "C" const Op1fCard op1f_card_scales OP1F_NAMED("op1f_card_scales");
#include "scale_engine.h"
#include "find_symbol_art.h"
static unsigned settings=0x10100; // v44 baseline settings (C as initial TONES root)
// Legacy layout retained except previously unused bits 9 (TONES), 10 (FIND) and 28–31 (root).
static const unsigned TONES_BIT=1u<<9, FIND_BIT=1u<<10, TONES_ROOT_MASK=15u<<28, VOICE_MASK=15u<<24;
enum PlayMode { SCALE_MODE, TONES_MODE, CHORD_MODE, FIND_MODE };
static unsigned play_mode(unsigned s){return s&FIND_BIT?FIND_MODE:((s>>12)&15 ? ((s&TONES_BIT)?TONES_MODE:CHORD_MODE):SCALE_MODE);}
static unsigned tones_root(unsigned s){return s>>28;}
static unsigned with_tones_root(unsigned s,unsigned root){return (s&~TONES_ROOT_MASK)|(root<<28);}
static unsigned voice_id(unsigned s){return (s>>24)&15;}
static const char* const play_names[]={"SCALE","TONES","CHORD","FIND"};
// File access only on display thread. Never write while USB disk owns storage.
static bool loaded;
static unsigned saved_s, pending_s, changed_ms;
static bool valid_settings(unsigned s) {
    return tones_root(s)<12 && voice_id(s)<VOICE_COUNT && !(s&(1u<<11)) && (!(s&(TONES_BIT|FIND_BIT))||((s>>12)&15)) && (s&(TONES_BIT|FIND_BIT))!=(TONES_BIT|FIND_BIT) && ((s>>20)&15)<10 && (s&15)<12 && ((s>>4)&15)<12 && ((s>>12)&15)<10 && ((s>>16)&15)<=QUALITY_HDIM;
}
static void persist(const Op1fFrame* f) {
    if(f->disk) return;
    unsigned s,was;
    if(!loaded) {
        unsigned file[4];
        int got=op1f_read(&op1f_card_scales,0,"current.bin",file,sizeof(file));
        if(got==OP1F_NOT_NOW || got==OP1F_NO_FOLDER || got==OP1F_FAILED) return;
        was=op1f_mask();
        if(got==(int)sizeof(file) && (file[0]==0x324c4353u || file[0]==0x334c4353u || file[0]==0x344c4353u || file[0]==0x354c4353u) && file[3]==(file[0]^file[1]^file[2]^0x9e3779b9u)  ) { unsigned stored=file[1]; if(file[0]==0x324c4353u) { unsigned old_voice=(stored>>24)&31; unsigned new_voice=old_voice<4?old_voice:old_voice<7?0:old_voice<18?old_voice-3:31; stored=(stored&~(31u<<24))|(new_voice<<24); } if((file[0]==0x354c4353u || (file[0]==0x344c4353u && !(stored&FIND_BIT)) || !(stored&(TONES_ROOT_MASK|TONES_BIT|FIND_BIT))) && valid_settings(stored)) { settings=stored; if(!((settings>>16)&15)) settings|=1u<<16;
            unsigned chord=(settings>>12)&15;
            if(!chord) chord=(settings>>20)&15;
            if(!chord) chord=2;
            unsigned q=normalize_quality(chord,(settings>>16)&15);
            settings=(settings&~(15u<<16))|(q<<16);
            unsigned v=normalize_voice(chord,q,voice_id(settings));
            settings=(settings&~VOICE_MASK)|(v<<24); }}
        saved_s=pending_s=settings;
        op1f_unmask(was); loaded=true; changed_ms=f->ms;
    }
    was=op1f_mask(); s=settings; op1f_unmask(was);
    if(s!=pending_s) {pending_s=s;changed_ms=f->ms;}
    if(s==saved_s) return;
    if(!f->popup && (unsigned)(f->ms-changed_ms)<750) return;
    // Preserve the established record layout; the unused third word is zero.
    unsigned file[4]; file[0]=(s&FIND_BIT)?0x354c4353u:(s&(TONES_BIT|TONES_ROOT_MASK))?0x344c4353u:0x334c4353u;file[1]=s;file[2]=0;file[3]=file[0]^s^0x9e3779b9u;
    if(op1f_write(&op1f_card_scales,0,"current.bin",file,sizeof(file))==(int)sizeof(file)) {saved_s=s;}
    else changed_ms=f->ms;
}
static unsigned stood;
static unsigned effective_fit(unsigned s) { return play_mode(s)==SCALE_MODE?((s>>8)&1):0; }
static int clamp_setting(int v, int max) { return v < 0 ? 0 : v > max ? max : v; }
static void refresh_chords(unsigned config);
// Audio/input thread queues selection turns; display thread resolves matches.
static int find_pending;
static unsigned find_mask,find_bass=12,find_count,find_selected;
static FindMatch find_matches[MAX_FIND_MATCHES];
// Physical blue/grey controls swap roles on harmonic pages only.
static unsigned menu_slot(unsigned mode,unsigned i) {
    return mode!=SCALE_MODE && (i==0||i==2) ? 2-i : i;
}
extern "C" int scales_input(const Op1fInput* e) OP1F_NAMED("scales_input");
extern "C" int scales_input(const Op1fInput* e) {
    if (e->bytes < 36) return 0;
    if (!e->mine) return 0;
    if(e->what!=OP1F_TURN || e->key>3) return 0;
    unsigned was=op1f_mask();
    const unsigned page=play_mode(settings);
    const unsigned knob=menu_slot(page,e->key);
    unsigned shift=knob*4;
    const bool chord_mode=page==CHORD_MODE, harmonic=page!=SCALE_MODE;
    if(knob==2 && chord_mode) {
        unsigned old=settings;
        unsigned voice=step_voice((old>>12)&15,(old>>16)&15,voice_id(old),e->turn>>10);
        settings=(old&~VOICE_MASK)|(voice<<24);
        unsigned config=settings;
        op1f_unmask(was);
        if(config!=old) refresh_chords(config);
        return 1;
    }
    if(knob==3) {
        unsigned mode=(unsigned)clamp_setting((int)page+(e->turn>>10),FIND_MODE);
        if(mode && !harmonic) {
            unsigned remembered=(settings>>20)&15;
            settings=(settings&~(15u<<12))|((remembered?remembered:2u)<<12);
        } else if(!mode && harmonic) {
            settings=(settings&~((15u<<20)|(15u<<12)))|(((settings>>12)&15)<<20);
        }
        settings=(settings&~(TONES_BIT|FIND_BIT))|(mode==TONES_MODE?TONES_BIT:mode==FIND_MODE?FIND_BIT:0);
        if(mode!=page && (mode==FIND_MODE||page==FIND_MODE))find_pending=0;
        if(mode) {
            if(!((settings>>16)&15)) settings|=1u<<16;
            unsigned q=normalize_quality((settings>>12)&15,(settings>>16)&15);
            settings=(settings&~(15u<<16))|(q<<16);
            unsigned v=normalize_voice((settings>>12)&15,q,voice_id(settings));
            settings=(settings&~VOICE_MASK)|(v<<24);
        }
        op1f_unmask(was); return 1;
    }
    if(page==FIND_MODE) {
        if(knob==2) {
            int delta=e->turn>>10;
            find_pending=clamp_setting(find_pending+delta+12,24)-12;
        }
        op1f_unmask(was);return 1;
    }
    if(knob==2 && page==TONES_MODE) {
        unsigned root=clamp_setting((int)tones_root(settings)+(e->turn>>10),11);
        settings=with_tones_root(settings,root);
        op1f_unmask(was);return 1;
    }
    const bool fit_control=knob==2 && !harmonic;
    if(knob==0 && harmonic) shift=12;
    if(fit_control) shift=8;
    if(knob==1 && harmonic) shift=16;
    unsigned& target=settings;
    const unsigned limits[4]={11,11,6,1};
    unsigned old=target;
    int minval=harmonic && (knob==0||knob==1)?1:0;
    int maxval=fit_control?1:(harmonic&&knob==0)?9:(harmonic&&knob==1)?6:limits[knob];
    unsigned next=harmonic && knob==1 ? step_quality((old>>12)&15,(old>>16)&15,e->turn>>10) : (unsigned)(minval+clamp_setting((int)((old>>shift)&15u)+(e->turn>>10)-minval,maxval-minval));
    target=(old & ~(15u<<shift)) | (next<<shift);
    if(harmonic) {
        unsigned q=normalize_quality((target>>12)&15,(target>>16)&15);
        target=(target&~(15u<<16))|(q<<16);
        unsigned v=normalize_voice((target>>12)&15,q,voice_id(target));
        target=(target&~VOICE_MASK)|(v<<24);
    }
    const bool refresh=chord_mode && target!=old;
    unsigned config=settings;
    op1f_unmask(was);
    if(refresh) refresh_chords(config);
    return 1;
}
struct Host { unsigned char held[2][256][MAX_TONES]; unsigned short count[128]; unsigned char physical[256], silent[256], chord_owner[512], trigger_velocity[512], trigger_root[512]; unsigned short fingers[128],find_notes[128]; unsigned char find_owner[512]; };
static Host hosts[2];
// Rebuild all held chord owners as a group. Keep unrelated direct notes alive,
// and retrigger shared chord tones only once. Silent fingering slots never own notes.
static void refresh_chords(unsigned config) {
    unsigned voice=normalize_voice((config>>12)&15,(config>>16)&15,voice_id(config));
    for(unsigned host=0;host<2;++host) {
        Host& h=hosts[host];
        unsigned char ends[128], begins[128];
        for(unsigned n=0;n<128;++n) {
            ((volatile unsigned char*)ends)[n]=0;
            ((volatile unsigned char*)begins)[n]=0;
        }
        unsigned was=op1f_mask();
        // Remove old chord ownership first, preserving other direct notes.
        for(unsigned id=0;id<512;++id) if(h.chord_owner[id]) {
            unsigned char* tones=h.held[id>>8][id&255];
            for(unsigned j=0;j<MAX_TONES;++j) if(tones[j] && --h.count[tones[j]-1]==0) ends[tones[j]-1]=1;
        }
        for(unsigned id=0;id<512;++id) if(h.chord_owner[id]) {
            unsigned char* tones=h.held[id>>8][id&255];
            unsigned root=h.trigger_root[id]-1;
            voiced_tones((config>>12)&15,(config>>16)&15,voice,root,tones);
            if(h.chord_owner[id]) for(unsigned j=0;j<MAX_TONES;++j) if(tones[j]) {
                unsigned n=tones[j]-1;
                if(h.count[n]++==0) begins[n]=h.trigger_velocity[id];
            }
        }
        op1f_unmask(was);
        for(unsigned n=0;n<128;++n) if(ends[n]) op1f_note_off(&op1f_card_scales,n,0);
        for(unsigned n=0;n<128;++n) if(begins[n]) op1f_note_on(&op1f_card_scales,n,begins[n],0);
    }
}

// Native SVG page: all text is created by the firmware, not the canvas font.
static void* document;
static bool tried;
static const unsigned layer_count=5;
static void* layers[24][layer_count];
// Follow the local keyboard register inferred from the latest physical key event.
static int display_base=60, previous_base=-1;
// display_base is the C anchor (physical key 7); the visible keyboard starts at F below it.
static const int white_offsets[]={-7,-5,-3,-1,0,2,4,5,7,9,11,12,14,16};
static const int black_offsets[]={-6,-4,-2,1,3,6,8,10,13,15};
static const int black_positions[]={0,1,2,4,5,7,8,9,11,12};
static void* flat_parts[24][2];
static void* root_flat;
static void* tones_flat;
static unsigned char previous[24];
static unsigned previous_s=~0u;
static void key_id(char* id,unsigned index,char suffix) {
    id[0]='k'; id[1]='a'+(char)index; id[2]=suffix; id[3]=0;
}
static const char* const display_names[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
static const char* const label_ids[]={"l0","l1","l2","l3"};
static const char* const value_ids[]={"v0","v1","v2","v3"};
static int mapped_pitch(unsigned s,int n,int base) {
    if(n<0||n>127)return -1;
    unsigned mode=play_mode(s);
    int out=(mode==CHORD_MODE||mode==FIND_MODE)?n:mode==TONES_MODE?tone_snap(tones_root(s),(s>>12)&15,(s>>16)&15,n,base):snap(s&15,(s>>4)&15,effective_fit(s),n,base);
    return out>=0&&out<=127?out:-1;
}
static unsigned key_state(int out,unsigned root,const unsigned char* active) {
    if(out<0) return 0;
    if(root==12) return active[out]==2?3:active[out]?4:0;
    if(active[out]) return 3;
    if(pc(out)==(int)root) return 2;
    return 1;
}
static unsigned display_root(unsigned s);
static void update_key(unsigned i,int n,int base,unsigned s,const unsigned char* active,bool shortkey,bool remap) {
    int out=mapped_pitch(s,n,base);
    if(out<0||out>127) out=-1;
    int pitch=out<0?-1:pc(out);
    // 0 disabled, 1 neutral, 2 root, 3 blue sounding/held, 4 chord sounding.
    unsigned state=key_state(out,display_root(s),active);
    if(!remap && previous[i]==state) return;
    for(unsigned j=0;j<layer_count;++j) if(layers[i][j]) op1f_show(layers[i][j],j==state);
    previous[i]=(unsigned char)state;
    char id[4]; key_id(id,i,'d');
    const char* text=pitch<0?"":display_names[pitch];
    bool light=state!=0;
    bool flat=text[0] && text[1]=='b';
    char letter[2]={text[0],0};
    op1f_text_set(document,id,light&&!flat?text:"",shortkey?28:30,OP1F_CENTRE);
    key_id(id,i,'t');
    op1f_text_set(document,id,!light&&!flat?text:"",shortkey?28:30,OP1F_CENTRE);
    key_id(id,i,'e'); op1f_text_set(document,id,light&&flat?letter:"",shortkey?28:30,OP1F_CENTRE);
    key_id(id,i,'u'); op1f_text_set(document,id,!light&&flat?letter:"",shortkey?28:30,OP1F_CENTRE);
    if(flat_parts[i][0])op1f_show(flat_parts[i][0],light&&flat);
    if(flat_parts[i][1])op1f_show(flat_parts[i][1],!light&&flat);
}

// Up to three dots per side, counting distinct sounding pitches outside the main range.
static void* dot_layers[6][2];
static unsigned char dot_previous[6];
static void dot_id(char* id,unsigned i,unsigned color){id[0]='m';id[1]='a'+(char)i;id[2]='1'+(char)color;id[3]=0;}
static void dot_states(unsigned char* states,const unsigned char* sounding,int base,bool chord){
    for(unsigned i=0;i<6;++i)((volatile unsigned char*)states)[i]=0;
    if(!chord)return;
    unsigned counts[2]={0,0}; bool roots[2]={false,false};
    for(int n=0;n<128;++n)if(sounding[n]&&(n<base-7||n>base+16)){
        unsigned side=n<base-7?0:1;
        if(counts[side]<3)++counts[side];
        if(sounding[n]==2)roots[side]=true;
    }
    for(unsigned side=0;side<2;++side)for(unsigned k=0;k<counts[side];++k)
        states[side*3+k]=(k==0&&roots[side])?2:1;
}
static void update_dots(const unsigned char* states){
    for(unsigned i=0;i<6;++i){if(dot_previous[i]==states[i])continue;for(unsigned j=0;j<2;++j)if(dot_layers[i][j])op1f_show(dot_layers[i][j],states[i]==j+1);dot_previous[i]=states[i];}
}
static void paint_dots(void* c,const unsigned char* states){
    const int xs[]={16,31,46,464,449,434};
    for(unsigned i=0;i<6;++i)if(states[i]){
        unsigned color=states[i]==2?OP1F_COLOUR(114,169,214):OP1F_COLOUR(184,184,184);
        for(int y=-5;y<=5;++y){int dx=5;while(dx>0&&dx*dx+y*y>25)--dx;op1f_paint_box(c,xs[i]-dx,192+y,2*dx+1,1,color);}
    }
}
// Exhaustive tests establish at most four interpretations. Center the dot
// group below the keyboard, preserving 16px dot spacing across all counts.
static const unsigned FIND_DOT_MAX=4, FIND_DOT_POSITIONS=2*FIND_DOT_MAX-1;
static void* find_dot_layers[FIND_DOT_POSITIONS][2];
static unsigned char find_dot_previous[FIND_DOT_POSITIONS];
static void find_dot_id(char* id,unsigned i,unsigned color){id[0]='q';id[1]='a'+(char)i;id[2]='1'+(char)color;id[3]=0;}
static unsigned find_dot_state(unsigned i,unsigned mode) {
    if(mode!=FIND_MODE||find_count<2||find_count>FIND_DOT_MAX)return 0;
    unsigned start=FIND_DOT_MAX-find_count;
    if(i<start||i>=start+2*find_count||((i-start)&1))return 0;
    return (i-start)/2==find_selected?2:1;
}
static int find_dot_x(unsigned i){return 240+8*((int)i-(int)FIND_DOT_MAX+1);}
static void update_find_dots(unsigned mode) {
    for(unsigned i=0;i<FIND_DOT_POSITIONS;++i){
        unsigned state=find_dot_state(i,mode);
        if(find_dot_previous[i]==state)continue;
        for(unsigned j=0;j<2;++j)if(find_dot_layers[i][j])op1f_show(find_dot_layers[i][j],state==j+1);
        find_dot_previous[i]=(unsigned char)state;
    }
}
static void paint_find_dots(void* c,unsigned mode){
    for(unsigned i=0;i<FIND_DOT_POSITIONS;++i){
        unsigned state=find_dot_state(i,mode);if(!state)continue;
        int x=find_dot_x(i);
        unsigned color=state==2?OP1F_COLOUR(192,192,192):OP1F_COLOUR(80,80,80);
        for(int y=-4;y<=4;++y){int dx=4;while(dx>0&&dx*dx+y*y>16)--dx;op1f_paint_box(c,x-dx,205+y,2*dx+1,1,color);}
    }
}
// The firmware text renderer uppercases lowercase letters. Use compact custom
// vector glyphs for the chord symbol (m/M, b, sus etc.) on the native page.
static void* symbol_layers[SYMBOL_POSITIONS];
static unsigned char symbol_visible[SYMBOL_POSITIONS];
static void symbol_id(char* id,unsigned n) {
    id[0]='z';id[1]='0';id[2]='0';
    while(n>=100){++id[1];n-=100;}
    while(n>=10){++id[2];n-=10;}
    id[3]='0'+(char)n;id[4]=0;
}
static unsigned find_symbol(unsigned mode,char* out) {
    out[0]=0;
    if(mode==FIND_MODE&&find_count)chord_symbol(find_matches[find_selected],out);
    unsigned n=0;while(out[n])++n;return n;
}
static bool symbol_glyph_on(unsigned idx,const char* text,unsigned length) {
    int pos=(int)symbol_positions[idx].offset+(int)length-1;
    return symbol_positions[idx].size==symbol_size(length) && pos>=0 && !(pos&1) && (unsigned)(pos/2)<length && text[pos/2]==symbol_positions[idx].letter;
}
static void update_symbol(unsigned mode) {
    char text[16];unsigned n=find_symbol(mode,text);
    for(unsigned i=0;i<SYMBOL_POSITIONS;++i) {
        bool on=symbol_glyph_on(i,text,n);
        if(symbol_visible[i]==on)continue;
        if(symbol_layers[i])op1f_show(symbol_layers[i],on);
        symbol_visible[i]=(unsigned char)on;
    }
}
static void paint_symbol(void* canvas,unsigned mode) {
    char text[16];unsigned n=find_symbol(mode,text);
    unsigned size=symbol_size(n),advance=symbol_advances[size];
    for(unsigned i=0;i<n;++i) {
        const SymbolBitmap* glyph=0;
        for(unsigned g=0;g<SYMBOL_BITMAPS;++g)if(symbol_bitmaps[g].letter==text[i]){glyph=&symbol_bitmaps[g];break;}
        if(!glyph)continue;
        int x=424-(int)(advance*n)/2+(int)(advance*i);
        for(unsigned y=0;y<24;++y){
            unsigned bits=glyph->rows[size][y];
            for(unsigned j=0;j<advance;){
                if(!(bits&(1u<<j))){++j;continue;}
                unsigned start=j++;while(j<advance&&(bits&(1u<<j)))++j;
                op1f_paint_box(canvas,x+(int)start,22+(int)y,j-start,1,OP1F_COLOUR(209,77,67));
            }
        }
    }
}
static void centered(void* canvas,int x,int y,const char* str,unsigned color,int scale) {
    int n=0; while(str[n]) ++n;
    if(n==2 && str[1]=='b') {
        char letter[2]={str[0],0}; int left=x-5*scale-(scale==4?0:1);
        op1f_paint_text(canvas,left,y,letter,color,scale);
        if(scale==4) {
            // Top-bar flat: thinner stem and bowl, with a clear gap after the letter.
            int bx=left+6*scale+2;
            op1f_paint_box(canvas,bx,y+3,2,23,color);
            op1f_paint_box(canvas,bx,y+13,10,2,color);
            op1f_paint_box(canvas,bx,y+24,10,2,color);
            op1f_paint_box(canvas,bx+8,y+15,2,9,color);
            return;
        }
        int bx=left+6*scale+2;
        op1f_paint_box(canvas,bx,y,scale,7*scale,color);
        op1f_paint_box(canvas,bx,y+3*scale,4*scale,scale,color);
        op1f_paint_box(canvas,bx,y+6*scale,4*scale,scale,color);
        op1f_paint_box(canvas,bx+3*scale,y+4*scale,scale,2*scale,color);
    } else op1f_paint_text(canvas,x-((6*n-1)*scale)/2,y,str,color,scale);
}
static void update_find(unsigned mode,const unsigned char* active,int delta) {
    unsigned mask=0,bass=12;
    if(mode==FIND_MODE)for(unsigned n=0;n<128;++n)if(active[n]){
        unsigned p=pc(n);if(bass==12)bass=p;mask|=1u<<p;
    }
    if(mask!=find_mask||bass!=find_bass){
        find_mask=mask;find_bass=bass;find_count=recognize_chords(mask,bass,find_matches);find_selected=0;
    }
    if(find_count)find_selected=(unsigned)clamp_setting((int)find_selected+delta,(int)find_count-1);
    else find_selected=0;
}
static unsigned display_root(unsigned s) {
    unsigned mode=play_mode(s);
    return (mode==CHORD_MODE||mode==FIND_MODE)?12:mode==TONES_MODE?tones_root(s):s&15;
}
// Number inversions by harmonic degree, not sorted pitch class: a ninth
// remains the fifth chord tone even when voiced below the third.
static const char* inversion_caption(const FindMatch& m,unsigned bass){
 static const char* const names[]={"ROOT","INV 1","INV 2","INV 3","INV 4","INV 5","INV 6"};
 if(bass>=12)return "";
 int intervals[MAX_TONES];unsigned n=base_intervals(m.chord,m.quality,intervals);
 for(unsigned i=0;i<n;++i)if(pc((int)m.root+intervals[i])==(int)bass)return names[i];
 return "";
}
static const char* find_inversion(unsigned mode) {
    return mode==FIND_MODE&&find_count&&find_selected<find_count?
        inversion_caption(find_matches[find_selected],find_bass):"";
}
static const char* menu_label(unsigned s,unsigned i) {
    unsigned mode=play_mode(s);
    i=menu_slot(mode,i);
    if(i==0)return mode==SCALE_MODE?"key":"chord";
    if(i==1)return mode==SCALE_MODE?"scale":"quality";
    if(i==2)return mode==SCALE_MODE?"fit":mode==CHORD_MODE?"voice":"root";
    return mode==FIND_MODE&&find_count?"name":"play";
}
static const char* menu_value(unsigned s,unsigned i) {
    unsigned mode=play_mode(s),chord=(s>>12)&15,q=(s>>16)&15;
    i=menu_slot(mode,i);
    if(mode==FIND_MODE && i<3){
        if(!find_count)return "-";
        const FindMatch& match=find_matches[find_selected];
        return i==0?chordnames[match.chord]:i==1?qualitynames[match.quality]:display_names[match.root];
    }
    if(i==0)return mode==SCALE_MODE?display_names[s&15]:chordnames[chord];
    if(i==1)return mode==SCALE_MODE?scales[(s>>4)&15].shortname:qualitynames[q];
    if(i==2)return mode==SCALE_MODE?fitnames[effective_fit(s)]:mode==TONES_MODE?display_names[tones_root(s)]:voicenames[normalize_voice(chord,q,voice_id(s))];
    return mode==FIND_MODE&&find_count?"":play_names[mode];
}
static void fallback(const Op1fFrame* f,unsigned s,const unsigned char* active,int base,const unsigned char* extra) {
    if(!f->canvas) return;
    void* c=f->canvas;
    const unsigned mode=play_mode(s);
    const unsigned colors[]={OP1F_COLOUR(88,144,188),OP1F_COLOUR(190,145,80),OP1F_COLOUR(162,164,166),OP1F_COLOUR(209,77,67)};
    op1f_paint_box(c,0,0,480,224,0);
    for(int i=0;i<4;++i) {
        centered(c,58+122*i,8,menu_label(s,i),colors[i],1);
        centered(c,58+122*i,23,menu_value(s,i),colors[i],3);
    }
    for(int i=0;i<24;++i) {
        bool sh=i>=14; int j=i-14;
        int n=base+(sh?black_offsets[j]:white_offsets[i]);
        int out=mapped_pitch(s,n,base);
        if(out<0||out>127) out=-1;
        int pitch=out<0?-1:pc(out);
        unsigned state=key_state(out,display_root(s),active);
        const unsigned fills[]={OP1F_COLOUR(64,64,64),OP1F_COLOUR(144,144,144),OP1F_COLOUR(192,192,192),OP1F_COLOUR(114,169,214),OP1F_COLOUR(184,184,184)};
        const int centers[]={16,51,85,119,154,188,223,257,292,326,361,395,429,464};
        const int cx=sh?(centers[black_positions[j]]+centers[black_positions[j]+1])>>1:centers[i];
        const int top=sh?56:90, bottom=sh?88:178;
        for(int y=top;y<bottom;++y) {
            int dy=y<top+16?top+15-y:y>=bottom-16?y-(bottom-16):0;
            int dx=15;
            while(dx>0 && dx*dx+dy*dy>256) --dx;
            op1f_paint_box(c,cx-dx,y,2*dx+1,1,fills[state]);
        }
        if(pitch>=0) centered(c,cx,sh?68:155,display_names[pitch],state==0?OP1F_COLOUR(176,176,176):OP1F_COLOUR(16,16,16),sh?1:2);
    }
    paint_dots(c,extra);paint_symbol(c,mode);paint_find_dots(c,mode);
    const char* inv=find_inversion(mode);
    if(inv[0])centered(c,424,198,inv,OP1F_COLOUR(144,144,144),2);
}
extern "C" void scales_frame(const Op1fFrame* f) OP1F_NAMED("scales_frame");
extern "C" void scales_frame(const Op1fFrame* f) {
    if(f->bytes<40) return;
    persist(f);
    if(!tried) {
        tried=true; document=op1f_picture(&op1f_card_scales,"scales.svg");
        if(document) { root_flat=op1f_node(document,"vf"); tones_flat=op1f_node(document,"tf");
 for(unsigned i=0;i<24;++i) {
            previous[i]=255;
            for(unsigned j=0;j<layer_count;++j) {char id[4];key_id(id,i,'0'+j);layers[i][j]=op1f_node(document,id);}
            char id[4];key_id(id,i,'f');flat_parts[i][0]=op1f_node(document,id);key_id(id,i,'g');flat_parts[i][1]=op1f_node(document,id);
        }
        for(unsigned i=0;i<SYMBOL_POSITIONS;++i){char id[5];symbol_id(id,i);symbol_layers[i]=op1f_node(document,id);symbol_visible[i]=0;if(symbol_layers[i])op1f_show(symbol_layers[i],0);}
        for(unsigned i=0;i<FIND_DOT_POSITIONS;++i){find_dot_previous[i]=254;for(unsigned j=0;j<2;++j){char id[4];find_dot_id(id,i,j);find_dot_layers[i][j]=op1f_node(document,id);if(find_dot_layers[i][j])op1f_show(find_dot_layers[i][j],0);}}
        for(unsigned i=0;i<6;++i){dot_previous[i]=254;for(unsigned j=0;j<2;++j){char id[4];dot_id(id,i,j);dot_layers[i][j]=op1f_node(document,id);if(dot_layers[i][j])op1f_show(dot_layers[i][j],0);}}
        }
    }
    if(!stood && op1f_page_stand_in(&op1f_card_scales,0,document)) stood=1;
    if(f->page!=&op1f_card_scales) return;
    unsigned char active[128], sounding[128];
    for(unsigned n=0;n<128;++n) {((volatile unsigned char*)active)[n]=0;((volatile unsigned char*)sounding)[n]=0;}
    unsigned was=op1f_mask(); unsigned s=settings; int base=display_base; unsigned mode=play_mode(s);int delta=find_pending;find_pending=0;
    for(unsigned h=0;h<2;++h) {
        for(unsigned n=0;n<128;++n) if(mode==FIND_MODE?hosts[h].find_notes[n]:hosts[h].count[n]) {
            if(!active[n]) active[n]=1;
            if(!sounding[n]) sounding[n]=1;
        }
        if(play_mode(s)==CHORD_MODE) {
            for(unsigned owner=0;owner<512;++owner) if(hosts[h].chord_owner[owner]) {
                unsigned r=hosts[h].trigger_root[owner];
                if(r) for(unsigned j=0;j<MAX_TONES;++j){unsigned n=hosts[h].held[owner>>8][owner&255][j];if(n&&pc(n-1)==pc(r-1)){active[n-1]=2;sounding[n-1]=2;}}
            }
            for(unsigned n=0;n<128;++n) if(hosts[h].fingers[n]) active[n]=2;
        }
    }
    op1f_unmask(was);
    unsigned old_mask=find_mask,old_bass=find_bass,old_selected=find_selected;
    update_find(mode,active,delta);
    if(mode==FIND_MODE&&find_count){
        unsigned root=find_matches[find_selected].root;
        for(unsigned n=0;n<128;++n)if(active[n]&&pc(n)==(int)root)active[n]=2;
    }
    bool find_changed=old_mask!=find_mask||old_bass!=find_bass||old_selected!=find_selected;
    unsigned char extra[6];dot_states(extra,sounding,base,mode==CHORD_MODE);
    if(!document) {fallback(f,s,active,base,extra);return;}
    bool remap=previous_s!=s || previous_base!=base || find_changed;
    if(remap) {
        update_symbol(mode);
        op1f_text_set(document,"fi",find_inversion(mode),110,OP1F_CENTRE);
        for(unsigned i=0;i<4;++i) {
            op1f_text_set(document,label_ids[i],menu_label(s,i),110,OP1F_CENTRE);
            const char* val=menu_value(s,i);
            bool flat=i==0 && mode!=CHORD_MODE && val[0] && val[1]=='b';
            op1f_text_set(document,value_ids[i],flat?"":menu_value(s,i),110,OP1F_CENTRE);
            if(i==0 || i==2){char letter[2]={val[0],0};op1f_text_set(document,i==0?"vr":"tr",flat?letter:"",110,OP1F_CENTRE);void* part=i==0?root_flat:tones_flat;if(part)op1f_show(part,flat);}
        }
    }
    for(unsigned i=0;i<14;++i) update_key(i,base+white_offsets[i],base,s,active,false,remap);
    for(unsigned i=0;i<10;++i) update_key(i+14,base+black_offsets[i],base,s,active,true,remap);
    update_dots(extra);update_find_dots(mode);
    previous_base=base;previous_s=s;
}
extern "C" void scales_run(unsigned host, unsigned how) OP1F_NAMED("scales_run");
extern "C" void scales_run(unsigned host, unsigned how) {
    (void)how;
    if (host >= 2) return;
    unsigned was = op1f_mask();
    for (unsigned i=0;i<256;++i) { for(unsigned j=0;j<MAX_TONES;++j) { hosts[host].held[0][i][j]=0; hosts[host].held[1][i][j]=0; } }
    for (unsigned i=0;i<128;++i) { hosts[host].count[i]=0; hosts[host].fingers[i]=0; hosts[host].find_notes[i]=0; }
    for(unsigned i=0;i<256;++i) { hosts[host].physical[i]=0; hosts[host].silent[i]=0; }
    for(unsigned i=0;i<512;++i) { hosts[host].chord_owner[i]=0; hosts[host].find_owner[i]=0; hosts[host].trigger_velocity[i]=0; hosts[host].trigger_root[i]=0; }
    op1f_unmask(was);
}
extern "C" int scales_key(const Op1fKey* e) OP1F_NAMED("scales_key");
extern "C" int scales_key(const Op1fKey* e) {
    if (e->bytes<32 || e->host>=2 || e->note>127) return 0;
    const bool down=e->what==OP1F_DOWN;
    if (!down && e->what!=OP1F_UP) return 0;
    if (down && (!e->velocity || e->velocity>127)) return 0;
    if (e->key < -128 || e->key > 127) return 0;
    const unsigned slot=(unsigned)(e->key+128);
    const unsigned source=e->from==OP1F_FROM_MIDI ? 1u : 0u;
    Host& h=hosts[e->host];
    unsigned was=op1f_mask();
    unsigned config=settings;
    unsigned char* held=h.held[source][slot];
    const unsigned id=source*256+slot;
    // Physical fingering is independent of MIDI note ownership.
    if(!source) {
        const unsigned old=h.physical[slot];
        if(old) --h.fingers[old-1];
        h.physical[slot]=down?(unsigned char)(e->note+1):0;
        if(down) {
            ++h.fingers[e->note];
            const int anchor=(int)e->note-(int)e->key+7;
            if(anchor>=0 && anchor<=127 && pc(anchor)==0) display_base=anchor;
        }
        if(h.silent[slot]) {
            if(!down) h.silent[slot]=0;
            op1f_unmask(was); return 1;
        }
        // Only a new physical key can become a silent fingering target.
        // Do not intercept an existing owner.
        if(down && !old && !held[0] && !h.chord_owner[id] && play_mode(config)==CHORD_MODE && h.count[e->note]) {
            for(unsigned owner=0;owner<512;++owner) if(h.chord_owner[owner]) {
                for(unsigned j=0;j<MAX_TONES;++j) if(h.held[owner>>8][owner&255][j]==e->note+1) {
                    h.silent[slot]=1;
                    op1f_unmask(was); return 1;
                }
            }
        }
    }
    // Remove the old FIND ownership before replacing/releasing this slot.
    if(h.find_owner[id]){if(held[0])--h.find_notes[held[0]-1];h.find_owner[id]=0;find_pending=0;}
    unsigned char next[MAX_TONES];
    unsigned char ends[MAX_TONES], begins[MAX_TONES];
    for(unsigned i=0;i<MAX_TONES;++i) { ((volatile unsigned char*)next)[i]=0; ((volatile unsigned char*)ends)[i]=0; ((volatile unsigned char*)begins)[i]=0; }
    if (down) {
        const int anchor=source ? 60 : (int)e->note-(int)e->key+7;
        if(!source && anchor>=0 && anchor<=127 && pc(anchor)==0) display_base=anchor;
        unsigned chord=(config>>12)&15;
        if(play_mode(config)==CHORD_MODE) {
            settings=with_tones_root(settings,pc(e->note));
            voiced_tones(chord,(config>>16)&15,normalize_voice(chord,(config>>16)&15,voice_id(config)),e->note,next);
        } else {int n=mapped_pitch(config,e->note,anchor);if(n>=0)next[0]=(unsigned char)(n+1);}
    }
    if(down && play_mode(config)==FIND_MODE && next[0]){
        h.find_owner[id]=1;++h.find_notes[next[0]-1];find_pending=0;
    }
    h.chord_owner[id]=down && play_mode(config)==CHORD_MODE;
    h.trigger_root[id]=h.chord_owner[id]?(unsigned char)(e->note+1):0;
    h.trigger_velocity[id]=h.chord_owner[id]?(unsigned char)e->velocity:0;
    // Preserve shared notes during repeated presses; only emit ownership transitions.
    for(unsigned i=0;i<MAX_TONES;++i) {
        unsigned old=held[i];
        if(!old) continue;
        bool keep=false;
        for(unsigned j=0;j<MAX_TONES;++j) if(next[j]==old) keep=true;
        if(!keep && --h.count[old-1]==0) ends[i]=old;
    }
    for(unsigned i=0;i<MAX_TONES;++i) {
        unsigned n=next[i];
        if(!n) continue;
        bool keep=false;
        for(unsigned j=0;j<MAX_TONES;++j) if(held[j]==n) keep=true;
        if(!keep && h.count[n-1]++==0) begins[i]=n;
    }
    for(unsigned i=0;i<MAX_TONES;++i) held[i]=next[i];
    op1f_unmask(was);
    for(unsigned i=0;i<MAX_TONES;++i) if(ends[i]) op1f_note_off(&op1f_card_scales,ends[i]-1,0);
    for(unsigned i=0;i<MAX_TONES;++i) if(begins[i]) op1f_note_on(&op1f_card_scales,begins[i]-1,e->velocity,0);
    return 1;
}

