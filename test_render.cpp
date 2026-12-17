#include <cassert>
#include <cstdio>
#include <cstring>
#define SCALES_RENDER_TEST
#include "examples/scales/scales.cpp"
extern "C" const Op1fCard op1f_card_scales={};
int op1f_note_on(const Op1fCard*,unsigned,unsigned,unsigned){return 1;}
void op1f_note_off(const Op1fCard*,unsigned,unsigned){}
static bool symbol_nodes[SYMBOL_POSITIONS];static bool find_visible[FIND_DOT_POSITIONS][3];static bool mini_visible[24][3];static bool visible[24][5];static char labels[24][4][8];static bool flats[24][2],rootflat,tonesflat; static char rootletter[8];
static char inversion[16],fallback_inv[16];
static char menu[4][2][16]; static unsigned paints; static char heading[16], value[16], dual[5][16];
void op1f_paint_text(void*,int x,int y,const char* t,unsigned color,int scale){
 ++paints;
 if(y==198){ assert(color==OP1F_COLOUR(144,144,144)&&scale==2);assert(x+((6*(int)strlen(t)-1)*scale)/2==424);strcpy(fallback_inv,t); }
}
void op1f_paint_box(void*,int,int,int,int,unsigned){++paints;}
void* op1f_picture(const Op1fCard*,const char*){return (void*)1;}
void* op1f_node(void*,const char* id){if(id[0]=='z'){unsigned i=(id[1]-'0')*100+(id[2]-'0')*10+id[3]-'0';assert(i<SYMBOL_POSITIONS);return &symbol_nodes[i];}if(id[0]=='q'){assert(id[1]>='a'&&(unsigned)(id[1]-'a')<FIND_DOT_POSITIONS&&id[2]>='1'&&id[2]<='2');return &find_visible[id[1]-'a'][id[2]-'0'];}if(id[0]=='m')return &mini_visible[id[1]-'a'][id[2]-'0'];if(id[0]=='v')return &rootflat; if(!strcmp(id,"tf"))return &tonesflat; if(id[2]=='f'||id[2]=='g')return &flats[id[1]-'a'][id[2]=='g'];return &visible[id[1]-'a'][id[2]-'0'];}
void op1f_show(void* part,int on){*(bool*)part=on;}
int op1f_text_set(void*,const char* id,const char* t,int width,unsigned align){assert(width>0&&align==OP1F_CENTRE);if((id[0]=='l'||id[0]=='v')&&id[1]>='0'&&id[1]<='3')strcpy(menu[id[1]-'0'][id[0]=='v'],t);const char* ids[]={"hm0","hm1","hf0","hf1","hs"};for(int i=0;i<5;++i)if(!strcmp(id,ids[i]))strcpy(dual[i],t);if(!strcmp(id,"fi"))strcpy(inversion,t);if(!strcmp(id,"vr"))strcpy(rootletter,t);if(!strcmp(id,"l2"))strcpy(heading,t);if(!strcmp(id,"v2"))strcpy(value,t);if(id[0]=='k'){assert(strlen(t)<8);strcpy(labels[id[1]-'a'][id[2]=='t'?1:id[2]=='e'?2:id[2]=='u'?3:0],t);}return 1;}
static void verify_inversion(const char* expected){assert(!strcmp(inversion,expected));assert(!strcmp(menu[3][0],*expected?"name":"play"));}
static void verify_symbol(const char* expected){unsigned n=strlen(expected),count=0;for(unsigned i=0;i<SYMBOL_POSITIONS;++i){int pos=(int)symbol_positions[i].offset+(int)n-1;bool on=symbol_positions[i].size==symbol_size(n)&&pos>=0&&!(pos&1)&&(unsigned)(pos/2)<n&&expected[pos/2]==symbol_positions[i].letter;assert(symbol_nodes[i]==on);count+=on;}assert(count==n);if(n)assert(!menu[3][1][0]);}
static void verify_find_dots(unsigned count,unsigned selected){
 for(unsigned i=0;i<FIND_DOT_POSITIONS;++i){
  unsigned expected=0;
  if(count>=2&&i>=FIND_DOT_MAX-count&&(i-(FIND_DOT_MAX-count))%2==0&&(i-(FIND_DOT_MAX-count))/2<count)expected=(i-(FIND_DOT_MAX-count))/2==selected?2:1;
  for(unsigned j=1;j<=2;++j)assert(find_visible[i][j]==(j==expected));
 }
}
static void verify(){
const unsigned mode=play_mode(settings);
assert(!tonesflat);
assert(!strcmp(menu[0][0],mode==SCALE_MODE?"key":mode==CHORD_MODE?"voice":"root"));
assert(!strcmp(menu[2][0],mode==SCALE_MODE?"fit":"chord"));
for(unsigned i=0;i<24;++i){unsigned n=0;for(unsigned j=0;j<5;++j)n+=visible[i][j];assert(n==1);assert((!!labels[i][0][0]+!!labels[i][1][0]+!!labels[i][2][0]+!!labels[i][3][0])==((play_mode(settings)==CHORD_MODE||play_mode(settings)==FIND_MODE)||!visible[i][0]));}}
int main(){Op1fFrame f={40,&op1f_card_scales,(void*)1};
for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned fit=0;fit<2;++fit)for(unsigned ch=0;ch<10;++ch){settings=r|(s<<4)|(fit<<8)|(ch<<12);scales_frame(&f);verify();verify_inversion("");}
settings=10|(9<<4);scales_frame(&f);verify();
settings=0;scales_frame(&f);assert(!strcmp(menu[0][0],"key")&&!strcmp(menu[0][1],"C")&&!strcmp(menu[3][1],"SCALE"));
const char* expected[]={"F","G","A","B","C","D","E","F","G","A","B","C","D","E"};
for(unsigned i=0;i<14;++i)assert(!strcmp(labels[i][0],expected[i]));
for(unsigned i=14;i<24;++i)assert(visible[i][0]);
scales_run(0,1);Op1fKey first={32,OP1F_DOWN,0,0,53,100,0,0};scales_key(&first);scales_frame(&f);assert(visible[0][3]&&!visible[7][3]);first.what=OP1F_UP;scales_key(&first);
settings=0;scales_run(0,1);Op1fKey k={32,OP1F_DOWN,0,7,60,100,0,0};scales_key(&k);scales_frame(&f);assert(visible[4][3]&&!visible[17][3]&&!visible[11][3]&&!visible[22][3]);k.what=OP1F_UP;scales_key(&k);scales_frame(&f);assert(visible[4][2]&&visible[17][0]);assert(!strcmp(heading,"fit")&&!strcmp(value,"MUTE"));f.shift=1;scales_frame(&f);assert(!strcmp(heading,"fit")&&!strcmp(value,"MUTE"));f.shift=0;scales_frame(&f);// Exact sounding pitches, including higher octaves and chord extensions.
settings=0x2100; // C major, WHITE, triad, SCALE
k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[4][3]);assert(!strcmp(menu[2][0],"chord")&&!strcmp(menu[2][1],"TRIAD")&&!strcmp(menu[3][0],"play")&&!strcmp(menu[3][1],"CHORD"));assert(!strcmp(menu[1][0],"quality")&&!strcmp(menu[1][1],"MAJ")&&!strcmp(menu[0][0],"voice")&&!strcmp(menu[0][1],"ROOT"));f.shift=1;scales_frame(&f);assert(!strcmp(menu[1][0],"quality")&&!strcmp(menu[1][1],"MAJ")&&!strcmp(menu[0][0],"voice")&&!strcmp(menu[0][1],"ROOT"));f.shift=0;
for(unsigned i=0;i<24;++i)assert(visible[i][4]==(i==6||i==8));
Op1fKey finger={32,OP1F_DOWN,0,11,64,100,0,0}; scales_key(&finger); scales_frame(&f); assert(visible[4][3]&&visible[6][3]&&visible[8][4]);
finger.what=OP1F_UP; scales_key(&finger); scales_frame(&f); assert(visible[6][4]&&!visible[6][3]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(!visible[i][3]);
settings=0x100;k.key=19;k.note=72;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[11][3]&&!visible[4][3]);k.what=OP1F_UP;scales_key(&k);
k.key=7;k.note=72;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(display_base==72&&visible[4][3]&&!visible[11][3]);k.what=OP1F_UP;scales_key(&k);
// Verify root, playable, muted and sounding states across both mappings.
unsigned char silent[128]={};
for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned fit=0;fit<2;++fit){
 for(int n=48;n<84;++n){int out=mapped_pitch(r|(s<<4)|(fit<<8),n,60);unsigned color=key_state(out,r,silent);
 assert(color==(out<0?0u:pc(out)==(int)r?2u:1u));}
}
settings=0x19100; // fixed major 13th, WHITE
k.key=7;k.note=60;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[4][3]&&visible[6][4]&&visible[8][4]&&visible[12][4]);
assert(!visible[0][3]&&!visible[2][3]&&!visible[11][3]);
k.what=OP1F_UP;scales_key(&k);
// Chord view mutes out-of-scale inputs, while sounding pitches override muted colors.
settings=0x22110; // fixed minor triad
scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(visible[i][0]);
assert(!strcmp(labels[0][1],"F")&&visible[2][0]);
assert(!strcmp(labels[18][3],"E")&&flats[18][1]);
k.key=7;k.note=60;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(visible[i][4]==(i==18||i==8));
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);
// C minor fixed major chord: E natural is outside the scale but still visible.
settings=0x12110;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(visible[i][4]==(i==6||i==8));
k.what=OP1F_UP;scales_key(&k);
// WHITE preference is overridden by MUTE while chords are enabled.
settings=0x22110;k.key=4;k.note=57;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[2][3]&&visible[4][4]&&visible[6][4]);
k.what=OP1F_UP;scales_key(&k);
settings=0x110;scales_frame(&f);assert(visible[15][0]&&!strcmp(labels[2][2],"A"));
k.key=7;k.note=60;

settings=0x2100;k.what=OP1F_DOWN;scales_key(&k);finger.what=OP1F_DOWN;scales_key(&finger);k.what=OP1F_UP;scales_key(&k);scales_frame(&f);assert(visible[6][3]&&visible[4][0]&&visible[8][0]);finger.what=OP1F_UP;scales_key(&finger);scales_frame(&f);assert(visible[6][0]);// VOICE visible for every fixed quality; SCALE page unchanged.
for(unsigned q=1;q<=6;++q){settings=0x2110|(q<<16);scales_frame(&f);assert(!strcmp(menu[0][0],"voice")&&!strcmp(menu[0][1],"ROOT")&&!strcmp(menu[1][0],"quality")&&!strcmp(menu[1][1],qualitynames[q]));}
settings=0x10110;scales_frame(&f);assert(!strcmp(menu[1][0],"scale")&&!strcmp(menu[1][1],"MIN"));
settings=0x1012100;scales_frame(&f);assert(!strcmp(menu[0][1],"INV1"));
k.key=7;k.note=60;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[4][3]&&visible[6][4]&&visible[8][4]&&visible[11][3]);
for(unsigned i=0;i<24;++i)if(i!=4&&i!=6&&i!=8&&i!=11)assert(visible[i][0]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);
settings=0x8012100;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f); // bass C3 is offscreen, must not fold to C5
assert(visible[4][3]&&visible[6][4]&&visible[8][4]&&visible[11][0]);
assert(mini_visible[0][2]);for(unsigned i=1;i<6;++i)for(unsigned j=0;j<3;++j)assert(!mini_visible[i][j]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);for(unsigned i=0;i<6;++i)for(unsigned j=0;j<3;++j)assert(!mini_visible[i][j]);
for(int base=0;base<=127;++base){unsigned char snd[128]={},states[6];for(int n=0;n<128;++n){snd[n]=2;dot_states(states,snd,base,true);for(unsigned j=0;j<6;++j)assert(states[j]==((n<base-7&&j==0)||(n>base+16&&j==3)?2:0));dot_states(states,snd,base,false);for(unsigned j=0;j<6;++j)assert(!states[j]);snd[n]=0;}}
{unsigned char snd[128]={},states[6];snd[0]=1;snd[1]=1;snd[2]=1;snd[3]=2;snd[100]=1;snd[101]=1;dot_states(states,snd,60,true);assert(states[0]==2&&states[1]==1&&states[2]==1&&states[3]==1&&states[4]==1&&states[5]==0);}
settings=0xB012100;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);assert(mini_visible[0][2]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);for(unsigned i=0;i<6;++i)for(unsigned j=0;j<3;++j)assert(!mini_visible[i][j]);
settings=0x73100;k.key=7;k.note=60;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(!strcmp(menu[2][1],"7TH")&&!strcmp(menu[1][1],"HDIM")&&!strcmp(menu[0][1],"ROOT"));
for(unsigned i=0;i<24;++i)assert(visible[i][4]==(i==18||i==19||i==21));
assert(visible[4][3]);k.what=OP1F_UP;scales_key(&k);scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(visible[i][0]);
// TONES uses physical white-key mapping, distinct root shading, and a blue ROOT control.
settings=0x12300;scales_frame(&f);verify();
assert(!strcmp(menu[2][1],"TRIAD")&&!strcmp(menu[1][1],"MAJ")&&!strcmp(menu[0][0],"root")&&!strcmp(menu[0][1],"C")&&!strcmp(menu[3][1],"TONES"));
assert(visible[4][2]&&visible[7][2]&&visible[10][2]&&visible[13][2]&&visible[5][1]&&visible[6][1]);
for(unsigned i=14;i<24;++i)assert(visible[i][0]&&!labels[i][0][0]&&!labels[i][1][0]&&!labels[i][2][0]&&!labels[i][3][0]);
k.key=9;k.note=62;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);assert(visible[5][3]&&!visible[6][3]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);assert(visible[5][1]);
settings=with_tones_root(settings,3);scales_frame(&f);assert(!strcmp(menu[0][0],"root")&&rootflat&&!tonesflat&&!strcmp(rootletter,"E")&&!menu[0][1][0]);
assert(visible[4][2]&&flats[4][0]&&!strcmp(labels[4][2],"E"));verify();
settings&=~TONES_BIT;scales_frame(&f);assert(!rootflat&&!tonesflat&&!strcmp(menu[0][0],"voice"));
settings|=TONES_BIT;scales_frame(&f);assert(rootflat&&!tonesflat);
// FIND: no generated root in idle/dyad, ambiguous C6/Am7 root highlight and dots.
settings=0x12500;scales_frame(&f);assert(!strcmp(menu[3][1],"FIND")&&!strcmp(menu[0][1],"-")&&!strcmp(menu[1][1],"-")&&!strcmp(menu[2][1],"-"));
verify_symbol("");verify_inversion("");for(unsigned i=0;i<FIND_DOT_POSITIONS;++i)assert(!find_visible[i][1]&&!find_visible[i][2]);
int find_keys[]={7,11,14,16};unsigned find_pitches[]={60,64,67,69};
for(unsigned i=0;i<4;++i){k.key=find_keys[i];k.note=find_pitches[i];k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);if(i<2){assert(!find_count&&visible[4][4]&&!strcmp(menu[3][1],"FIND"));verify_symbol("");}}
assert(find_count==2&&visible[4][3]&&visible[6][4]&&visible[8][4]&&visible[9][4]);
assert(!strcmp(menu[2][1],"6TH")&&!strcmp(menu[1][1],"MAJ")&&!strcmp(menu[0][1],"C"));
verify_find_dots(2,0);verify_symbol("C6");verify_inversion("ROOT");
Op1fInput turn={36,OP1F_TURN,0,1024,0,0,0,1};scales_input(&turn);scales_frame(&f);
assert(!strcmp(menu[2][1],"7TH")&&!strcmp(menu[1][1],"MIN")&&!strcmp(menu[0][1],"A")&&visible[4][4]&&visible[9][3]);
verify_find_dots(2,1);verify_symbol("Am7");verify_inversion("INV 1");
for(unsigned i=0;i<4;++i){k.key=find_keys[i];k.note=find_pitches[i];k.what=OP1F_UP;scales_key(&k);}
scales_frame(&f);assert(!find_count&&!strcmp(menu[0][1],"-")&&!strcmp(menu[3][1],"FIND"));
verify_symbol("");verify_inversion("");for(unsigned i=0;i<FIND_DOT_POSITIONS;++i)assert(!find_visible[i][1]&&!find_visible[i][2]);
// Flat root and unique/ambiguous handling: Eb major.
unsigned ep[]={63,67,70};int ek[]={10,14,17};
for(unsigned i=0;i<3;++i){k.key=ek[i];k.note=ep[i];k.what=OP1F_DOWN;scales_key(&k);}
scales_frame(&f);assert(find_count>=1&&rootflat&&!tonesflat&&!strcmp(rootletter,"E")&&visible[18][3]);verify_symbol("Eb");verify_inversion("ROOT");
for(unsigned i=0;i<3;++i){k.key=ek[i];k.note=ep[i];k.what=OP1F_UP;scales_key(&k);}
// B half-diminished seventh, B-D-F-A, from device screenshot.
unsigned bp[]={59,62,65,69};int bk[]={6,9,12,16};
for(unsigned i=0;i<4;++i){k.key=bk[i];k.note=bp[i];k.what=OP1F_DOWN;scales_key(&k);}
scales_frame(&f);assert(!strcmp(menu[2][1],"7TH")&&!strcmp(menu[1][1],"HDIM")&&!strcmp(menu[0][1],"B"));verify_symbol("Bh7");verify_inversion("ROOT");
for(unsigned i=0;i<4;++i){k.key=bk[i];k.note=bp[i];k.what=OP1F_UP;scales_key(&k);}
scales_frame(&f);assert(!strcmp(menu[3][1],"FIND"));verify_symbol("");
settings=0x10100;scales_frame(&f);assert(!tonesflat&&!strcmp(menu[3][1],"SCALE"));verify_symbol("");verify_inversion("");for(unsigned i=0;i<FIND_DOT_POSITIONS;++i)assert(!find_visible[i][1]&&!find_visible[i][2]);
// Live held MIDI bass updates and all C major seventh positions.
settings=0x12500;
const unsigned maj7[4][4]={{60,64,67,71},{64,67,71,72},{67,71,72,76},{71,72,76,79}};
const char* invlabels[]={"ROOT","INV 1","INV 2","INV 3"};
auto midi=[](unsigned n,bool down){Op1fKey e={32,down?OP1F_DOWN:OP1F_UP,0,(int)n,n,down?100u:0u,0,OP1F_FROM_MIDI};scales_key(&e);};
for(unsigned j=0;j<4;++j){
 for(unsigned n:maj7[j])midi(n,true);
 scales_frame(&f);verify_symbol("CM7");verify_inversion(invlabels[j]);
 // Canvas fallback agrees with native page and is centered below col 4.
 unsigned char empty[128]={},extra[6]={};strcpy(fallback_inv,"");fallback(&f,settings,empty,60,extra);assert(!strcmp(fallback_inv,invlabels[j]));
 midi(48,true);scales_frame(&f);verify_inversion("ROOT");
 midi(48,false);scales_frame(&f);verify_inversion(invlabels[j]);
 // Leaving FIND hides indicator; re-entering with FIND-owned notes restores it.
 settings&=~FIND_BIT;scales_frame(&f);verify_inversion("");
 settings|=FIND_BIT;scales_frame(&f);verify_inversion(invlabels[j]);
 for(unsigned n:maj7[j])midi(n,false);
 scales_frame(&f);verify_inversion("");verify_symbol("");
}
assert(!strcmp(inversion_caption(FindMatch{0,9,1},2),"INV 4"));
assert(!strcmp(inversion_caption(FindMatch{0,9,1},5),"INV 5"));
assert(!strcmp(inversion_caption(FindMatch{0,9,1},9),"INV 6"));
assert(!strcmp(inversion_caption(FindMatch{0,6,5},2),"INV 1"));
assert(!strcmp(inversion_caption(FindMatch{0,2,1},1),""));
unsigned invcases=0;
for(unsigned mask=1;mask<4096;++mask)for(unsigned bass=0;bass<12;++bass)if(mask&(1u<<bass)){
 FindMatch matches[MAX_FIND_MATCHES];unsigned count=recognize_chords(mask,bass,matches);
 for(unsigned i=0;i<count;++i){
  const FindMatch& m=matches[i];const char* inv=inversion_caption(m,bass);
  assert(*inv&&(!strcmp(inv,"ROOT"))==(m.root==bass));
  find_count=count;find_selected=i;find_bass=bass;find_matches[i]=m;
  assert(!strcmp(find_inversion(FIND_MODE),inv)&&!find_inversion(CHORD_MODE)[0]);
  ++invcases;
 }
}
printf("%u matched chord/bass inversion readouts passed\n",invcases);
// Validate every possible ambiguity count and selection.
for(unsigned count=2;count<=FIND_DOT_MAX;++count)for(unsigned sel=0;sel<count;++sel){
 find_count=count;find_selected=sel;
 unsigned shown=0;
 for(unsigned i=0;i<FIND_DOT_POSITIONS;++i){
  unsigned state=find_dot_state(i,FIND_MODE);
  if(state){assert(i==FIND_DOT_MAX-count+shown*2);assert(state==(shown==sel?2u:1u));assert(find_dot_x(i)==240-8*((int)count-1)+16*(int)shown);++shown;}
  assert(!find_dot_state(i,SCALE_MODE));
 }
 assert(shown==count);
}
find_count=0;find_selected=0;
f.shift=0;document=0;scales_frame(&f);assert(paints>24);puts("fallback paint test passed");puts("2880 native-document state combinations and live voicing feedback passed (mock SDK)");}
