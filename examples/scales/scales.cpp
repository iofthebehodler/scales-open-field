// Scales v20: scale quantization and chords, adapted from the MIT-licensed OP-XY Scales player.
#include "build_r3_card.h"
extern "C" const Op1fCard op1f_card_scales OP1F_NAMED("op1f_card_scales");
#include "scale_engine.h"
#include "arp_engine.h"
static unsigned arp_settings=0x100; // rate off, up, normal, one octave
static unsigned page;
static unsigned settings=0x400; // C major, WHITE, chord OFF, SCALE quality
// File access only on display thread. Never write while USB disk owns storage.
static bool loaded;
static unsigned saved_s, saved_a, pending_s, pending_a, changed_ms;
static bool valid_settings(unsigned s,unsigned a) {
    return !(s>>20) && !(a>>16) && (s&15)<12 && ((s>>4)&15)<12 && ((s>>8)&15)<5 && ((s>>12)&15)<10 && ((s>>16)&15)<7 && (a&15)<10 && ((a>>4)&15)<6 && ((a>>8)&15)<3 && ((a>>12)&15)<4;
}
static void persist(const Op1fFrame* f) {
    if(f->disk) return;
    unsigned s,a,was;
    if(!loaded) {
        unsigned file[4];
        int got=op1f_read(&op1f_card_scales,0,"current.bin",file,sizeof(file));
        if(got==OP1F_NOT_NOW || got==OP1F_NO_FOLDER || got==OP1F_FAILED) return;
        was=op1f_mask();
        if(got==(int)sizeof(file) && file[0]==0x314c4353u && file[3]==(file[0]^file[1]^file[2]^0x9e3779b9u) && valid_settings(file[1],file[2])) { settings=file[1]; arp_settings=file[2]; }
        saved_s=pending_s=settings; saved_a=pending_a=arp_settings;
        op1f_unmask(was); loaded=true; changed_ms=f->ms;
    }
    was=op1f_mask(); s=settings; a=arp_settings; op1f_unmask(was);
    if(s!=pending_s || a!=pending_a) {pending_s=s;pending_a=a;changed_ms=f->ms;}
    if(s==saved_s && a==saved_a) return;
    if(!f->popup && (unsigned)(f->ms-changed_ms)<750) return;
    unsigned file[4]; file[0]=0x314c4353u;file[1]=s;file[2]=a;file[3]=file[0]^s^a^0x9e3779b9u;
    if(op1f_write(&op1f_card_scales,0,"current.bin",file,sizeof(file))==(int)sizeof(file)) {saved_s=s;saved_a=a;}
    else changed_ms=f->ms;
}
static unsigned stood;
static int clamp_setting(int v, int max) { return v < 0 ? 0 : v > max ? max : v; }
extern "C" int scales_input(const Op1fInput* e) OP1F_NAMED("scales_input");
extern "C" int scales_input(const Op1fInput* e) {
    if (e->bytes < 36) return 0;
    if (!e->mine) return 0;
    if(e->key>=54 && e->key<=57 && e->what==OP1F_DOWN) {
        unsigned was=op1f_mask(); page^=1; op1f_unmask(was); return 1;
    }
    if(e->what!=OP1F_TURN || e->key>3) return 0;
    unsigned shift=e->key*4;
    if(!page && e->key==2) shift=e->shift?8:16;
    unsigned was=op1f_mask();
    unsigned& target=page?arp_settings:settings;
    const unsigned limits[2][4]={{11,11,6,9},{9,5,2,3}};
    unsigned old=target;
    unsigned next=(unsigned)clamp_setting((int)((old>>shift)&15u)+(e->turn>>10), (!page && e->key==2 && e->shift)?4:limits[page][e->key]);
    target=(old & ~(15u<<shift)) | (next<<shift);
    op1f_unmask(was);
    return 1;
}
struct Host { unsigned char held[2][256][MAX_TONES]; unsigned short count[128]; unsigned char arp_velocity[512]; unsigned short order[512]; unsigned used; ArpState arp; };
static Host hosts[2];
// Native SVG page: all text is created by the firmware, not the canvas font.
static void* document;
static bool tried;
static void* layers[24][5];
static void* flat_parts[24][2];
static void* root_flat;
static unsigned char previous[24];
static unsigned previous_s=~0u, previous_a=~0u, previous_page=~0u, previous_fit_view=~0u;
static void key_id(char* id,unsigned index,char suffix) {
    id[0]='k'; id[1]='a'+(char)index; id[2]=suffix; id[3]=0;
}
static const char* const display_names[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
static const char* const label_ids[]={"l0","l1","l2","l3"};
static const char* const value_ids[]={"v0","v1","v2","v3"};
static const char* const top_labels[2][4]={{"key","scale","mode","chord"},{"rate","direction","length","range"}};
static void update_key(unsigned i,int n,unsigned root,unsigned scale,unsigned fit,const unsigned char* active,bool shortkey,bool remap) {
    int out=snap(root,scale,fit,n,60);
    int pitch=out<0?-1:pc(out);
    // 0 disabled, 1 natural, 2 remapped, 3 root, 4 live. White mode uses output membership.
    unsigned state=pitch<0?0:active[pitch]?4:(fit!=4 && out!=n)?2:pitch==(int)root?3:1;
    if(!remap && previous[i]==state) return;
    for(unsigned j=0;j<5;++j) if(layers[i][j]) op1f_show(layers[i][j],j==state);
    previous[i]=(unsigned char)state;
    char id[4]; key_id(id,i,'d');
    const char* text=pitch<0?"":display_names[pitch];
    bool light=state==1||state==3||state==4;
    bool flat=text[0] && text[1]=='b';
    char letter[2]={text[0],0};
    op1f_text_set(document,id,light&&!flat?text:"",shortkey?20:29,OP1F_CENTRE);
    key_id(id,i,'t');
    op1f_text_set(document,id,!light&&!flat?text:"",shortkey?20:29,OP1F_CENTRE);
    key_id(id,i,'e'); op1f_text_set(document,id,light&&flat?letter:"",shortkey?20:29,OP1F_CENTRE);
    key_id(id,i,'u'); op1f_text_set(document,id,!light&&flat?letter:"",shortkey?20:29,OP1F_CENTRE);
    if(flat_parts[i][0])op1f_show(flat_parts[i][0],light&&flat);
    if(flat_parts[i][1])op1f_show(flat_parts[i][1],!light&&flat);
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
static void fallback(const Op1fFrame* f,unsigned s,unsigned a,unsigned pg,const unsigned char* active,bool show_fit) {
    if(!f->canvas) return;
    void* c=f->canvas;
    const unsigned root=s&15,scale=(s>>4)&15,fit=(s>>8)&15;
    const unsigned colors[]={OP1F_COLOUR(88,144,188),OP1F_COLOUR(190,145,80),OP1F_COLOUR(162,164,166),OP1F_COLOUR(205,85,75)};
    const char* values[2][4]={{display_names[root],scales[scale].shortname,(show_fit?fitnames[fit]:qualitynames[(s>>16)&15]),chordnames[(s>>12)&15]},{rate_names[a&15],dir_names[(a>>4)&15],gate_names[(a>>8)&15],range_names[(a>>12)&15]}};
    op1f_paint_box(c,0,0,480,224,0);
    for(int i=0;i<4;++i) {
        if(!pg && i==2) {
            const unsigned dim=OP1F_COLOUR(85,85,85);
            centered(c,281,8,"mode",show_fit?dim:colors[i],1);
            centered(c,305,8,"/",dim,1);
            centered(c,324,8,"fit",show_fit?colors[i]:dim,1);
        } else centered(c,58+122*i,8,top_labels[pg][i],colors[i],1);
        centered(c,58+122*i,26,values[pg][i],colors[i],4);
    }
    const int whites[]={0,2,4,5,7,9,11}, blacks[]={1,3,6,8,10}, positions[]={0,1,3,4,5,7,8,10,11,12};
    for(int i=0;i<24;++i) {
        bool sh=i>=14; int j=i-14;
        int n=sh?60+blacks[j<5?j:j-5]+(j>=5?12:0):60+whites[i<7?i:i-7]+(i>=7?12:0);
        int x=sh?32+32*positions[j]:14+32*i, w=sh?26:30;
        int out=snap(root,scale,fit,n,60), pitch=out<0?-1:pc(out);
        unsigned state=pitch<0?0:active[pitch]?4:(fit!=4 && out!=n)?2:pitch==(int)root?3:1;
        const unsigned fills[]={OP1F_COLOUR(24,24,24),OP1F_COLOUR(170,170,170),sh?OP1F_COLOUR(39,41,43):OP1F_COLOUR(81,82,85),colors[0],OP1F_COLOUR(90,152,120)};
        if(sh) op1f_paint_box(c,x-2,75,w+4,66,0);
        op1f_paint_box(c,x,76,w,sh?63:104,fills[state]);
        if(pitch>=0) centered(c,x+w/2,sh?119:156,display_names[pitch],state==2?OP1F_COLOUR(176,176,176):OP1F_COLOUR(16,16,16),sh?1:2);
    }
}
extern "C" void scales_frame(const Op1fFrame* f) OP1F_NAMED("scales_frame");
extern "C" void scales_frame(const Op1fFrame* f) {
    if(f->bytes<40) return;
    persist(f);
    if(!tried) {
        tried=true; document=op1f_picture(&op1f_card_scales,"scales.svg");
        if(document) { root_flat=op1f_node(document,"vf");
 for(unsigned i=0;i<24;++i) {
            previous[i]=255;
            for(unsigned j=0;j<5;++j) {char id[4];key_id(id,i,'0'+j);layers[i][j]=op1f_node(document,id);}
            char id[4];key_id(id,i,'f');flat_parts[i][0]=op1f_node(document,id);key_id(id,i,'g');flat_parts[i][1]=op1f_node(document,id);
        }}
    }
    if(!stood && op1f_page_stand_in(&op1f_card_scales,0,document)) stood=1;
    if(f->page!=&op1f_card_scales) return;
    unsigned char active[12]={0};
    unsigned was=op1f_mask(); unsigned s=settings,a=arp_settings,pg=page;
    for(unsigned h=0;h<2;++h) {
        for(unsigned n=0;n<128;++n) if(hosts[h].count[n]) active[pc(n)]=1;
        if(hosts[h].arp.sounding) active[pc(hosts[h].arp.sounding-1)]=1;
    }
    op1f_unmask(was);
    unsigned root=s&15,scale=(s>>4)&15,fit=(s>>8)&15;
    const bool show_fit=!pg && f->shift!=0;
    if(!document) {fallback(f,s,a,pg,active,show_fit);return;}
    bool remap=previous_s!=s;
    if(remap||previous_a!=a||previous_page!=pg||previous_fit_view!=show_fit) {
        const char* values[2][4]={{display_names[root],scales[scale].shortname,(show_fit?fitnames[fit]:qualitynames[(s>>16)&15]),chordnames[(s>>12)&15]},{rate_names[a&15],dir_names[(a>>4)&15],gate_names[(a>>8)&15],range_names[(a>>12)&15]}};
        op1f_text_set(document,"hs",pg?"":"/",12,OP1F_CENTRE);
        // Separate colored placeholders; only one text per parameter is populated.
        op1f_text_set(document,"hm0",!pg&&!show_fit?"mode":"",42,OP1F_CENTRE);
        op1f_text_set(document,"hm1",!pg&&show_fit?"mode":"",42,OP1F_CENTRE);
        op1f_text_set(document,"hf0",!pg&&show_fit?"fit":"",32,OP1F_CENTRE);
        op1f_text_set(document,"hf1",!pg&&!show_fit?"fit":"",32,OP1F_CENTRE);
        for(unsigned i=0;i<4;++i) {
            op1f_text_set(document,label_ids[i],!pg && i==2?"":top_labels[pg][i],110,OP1F_CENTRE);
            bool flat=!pg && i==0 && display_names[root][1]=='b';
            op1f_text_set(document,value_ids[i],flat?"":values[pg][i],110,OP1F_CENTRE);
            if(i==0){char letter[2]={display_names[root][0],0};op1f_text_set(document,"vr",flat?letter:"",110,OP1F_CENTRE);if(root_flat)op1f_show(root_flat,flat);}
        }
    }
    const int whites[]={0,2,4,5,7,9,11};
    const int blacks[]={1,3,6,8,10};
    for(unsigned i=0;i<14;++i) update_key(i,60+whites[i<7?i:i-7]+(i>=7?12:0),root,scale,fit,active,false,remap);
    for(unsigned i=0;i<10;++i) update_key(i+14,60+blacks[i<5?i:i-5]+(i>=5?12:0),root,scale,fit,active,true,remap);
    previous_s=s;previous_a=a;previous_page=pg;previous_fit_view=show_fit;
}
extern "C" void scales_run(unsigned host, unsigned how) OP1F_NAMED("scales_run");
extern "C" void scales_run(unsigned host, unsigned how) {
    (void)how;
    if (host >= 2) return;
    unsigned was = op1f_mask();
    for (unsigned i=0;i<256;++i) { for(unsigned j=0;j<MAX_TONES;++j) { hosts[host].held[0][i][j]=0; hosts[host].held[1][i][j]=0; } }
    for (unsigned i=0;i<128;++i) hosts[host].count[i]=0;
    for(unsigned i=0;i<512;++i) hosts[host].arp_velocity[i]=0;
    hosts[host].used=0; hosts[host].arp.reset();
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
    unsigned char next[MAX_TONES];
    unsigned char ends[MAX_TONES], begins[MAX_TONES];
    for(unsigned i=0;i<MAX_TONES;++i) { ((volatile unsigned char*)next)[i]=0; ((volatile unsigned char*)ends)[i]=0; ((volatile unsigned char*)begins)[i]=0; }
    if (down) {
        const int anchor=source ? 60 : (int)e->note-(int)e->key+7;
        chord_tones(config&15,(config>>4)&15,(config>>8)&15,(config>>12)&15,e->note,anchor,next,(config>>16)&15);
    }
    // A held key keeps its direct/arp assignment until release.
    unsigned id=source*256+slot;
    bool wasarp=h.arp_velocity[id]!=0;
    bool occupied=held[0]!=0;
    if(wasarp || (down && !occupied && (arp_settings&15))) {
        if(down && next[0]) {
            if(!wasarp) h.order[h.used++]=(unsigned short)id;
            h.arp_velocity[id]=(unsigned char)e->velocity;
            for(unsigned i=0;i<MAX_TONES;++i) held[i]=next[i];
        } else if(wasarp) {
            h.arp_velocity[id]=0;
            for(unsigned i=0;i<MAX_TONES;++i) held[i]=0;
            unsigned j=0; while(j<h.used && h.order[j]!=id) ++j;
            if(j<h.used) { --h.used; for(;j<h.used;++j) h.order[j]=h.order[j+1]; }
        }
        op1f_unmask(was); return 1;
    }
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
    unsigned cut=0;
    for(unsigned i=0;i<MAX_TONES;++i) if(begins[i] && begins[i]==h.arp.sounding) { cut=begins[i]; h.arp.sounding=0; }
    op1f_unmask(was);
    if(cut) op1f_note_off(&op1f_card_scales,cut-1,0);
    for(unsigned i=0;i<MAX_TONES;++i) if(ends[i]) op1f_note_off(&op1f_card_scales,ends[i]-1,0);
    for(unsigned i=0;i<MAX_TONES;++i) if(begins[i]) op1f_note_on(&op1f_card_scales,begins[i]-1,e->velocity,0);
    return 1;
}

extern "C" void scales_tick(const Op1fTick* now) OP1F_NAMED("scales_tick");
extern "C" void scales_tick(const Op1fTick* now) {
    if(now->bytes<32 || now->host>=2) return;
    Host& h=hosts[now->host];
    unsigned was=op1f_mask();
    unsigned cfg=arp_settings, rate=cfg&15;
    unsigned end=0, begin=0, velocity=0;
    if(!rate || !h.used) { end=h.arp.sounding; unsigned seed=h.arp.seed; h.arp.reset(); if(seed) h.arp.seed=seed; }
    else {
        if(h.arp.gate && !--h.arp.gate) { end=h.arp.sounding; h.arp.sounding=0; }
        if(h.arp.wait) --h.arp.wait;
        if(!h.arp.wait) {
            if(h.arp.sounding) { end=h.arp.sounding; h.arp.sounding=0; }
            ArpPool pool; pool.clear();
            for(unsigned j=0;j<h.used;++j) {
                unsigned id=h.order[j];
                for(unsigned k=0;k<MAX_TONES;++k) { unsigned n=h.held[id>>8][id&255][k]; if(n) pool.add(n,h.arp_velocity[id]); }
            }
            ArpPool spread; spread.clear();
            for(unsigned oct=0;oct<=((cfg>>12)&15);++oct)
                for(unsigned j=0;j<pool.size;++j) { unsigned n=pool.order[j]+12*oct; if(n<=128) spread.add(n,pool.velocity[pool.order[j]-1]); }
            begin=h.arp.next(spread,(cfg>>4)&15);
            h.arp.wait=periods[rate]; h.arp.gate=gate_ticks(rate,(cfg>>8)&15);
            if(begin && !h.count[begin-1]) { velocity=spread.velocity[begin-1]; h.arp.sounding=begin; } else begin=0;
        }
    }
    op1f_unmask(was);
    if(end) op1f_note_off(&op1f_card_scales,end-1,0);
    if(begin) op1f_note_on(&op1f_card_scales,begin-1,velocity,0);
}
