#include <cassert>
#include <cstdio>
#include <cstring>
#define SCALES_RENDER_TEST
#include "examples/scales/scales.cpp"
extern "C" const Op1fCard op1f_card_scales={};
int op1f_note_on(const Op1fCard*,unsigned,unsigned,unsigned){return 1;}
void op1f_note_off(const Op1fCard*,unsigned,unsigned){}
static bool mini_visible[24][3];static bool visible[24][4];static char labels[24][4][8];static bool flats[24][2],rootflat;
static char menu[4][2][16]; static unsigned paints; static char heading[16], value[16], dual[5][16];
void op1f_paint_text(void*,int,int,const char*,unsigned,int){++paints;}
void op1f_paint_box(void*,int,int,int,int,unsigned){++paints;}
void* op1f_picture(const Op1fCard*,const char*){return (void*)1;}
void* op1f_node(void*,const char* id){if(id[0]=='m')return &mini_visible[id[1]-'a'][id[2]-'0'];if(id[0]=='v')return &rootflat; if(id[2]=='f'||id[2]=='g')return &flats[id[1]-'a'][id[2]=='g'];return &visible[id[1]-'a'][id[2]-'0'];}
void op1f_show(void* part,int on){*(bool*)part=on;}
int op1f_text_set(void*,const char* id,const char* t,int width,unsigned align){assert(width>0&&align==OP1F_CENTRE);if((id[0]=='l'||id[0]=='v')&&id[1]>='0'&&id[1]<='3')strcpy(menu[id[1]-'0'][id[0]=='v'],t);const char* ids[]={"hm0","hm1","hf0","hf1","hs"};for(int i=0;i<5;++i)if(!strcmp(id,ids[i]))strcpy(dual[i],t);if(!strcmp(id,"l2"))strcpy(heading,t);if(!strcmp(id,"v2"))strcpy(value,t);if(id[0]=='k'){assert(strlen(t)<8);strcpy(labels[id[1]-'a'][id[2]=='t'?1:id[2]=='e'?2:id[2]=='u'?3:0],t);}return 1;}
static void verify(){for(unsigned i=0;i<24;++i){unsigned n=0;for(unsigned j=0;j<4;++j)n+=visible[i][j];assert(n==1);assert((!!labels[i][0][0]+!!labels[i][1][0]+!!labels[i][2][0]+!!labels[i][3][0])==(((settings>>12)&15)!=0||!visible[i][0]));}}
int main(){Op1fFrame f={40,&op1f_card_scales,(void*)1};
for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned fit=0;fit<2;++fit)for(unsigned ch=0;ch<10;++ch){settings=r|(s<<4)|(fit<<8)|(ch<<12);scales_frame(&f);verify();}
settings=10|(9<<4);scales_frame(&f);verify();
settings=0;scales_frame(&f);assert(!strcmp(menu[0][0],"key")&&!strcmp(menu[0][1],"C")&&!strcmp(menu[3][1],"SCALE"));
const char* expected[]={"F","G","A","B","C","D","E","F","G","A","B","C","D","E"};
for(unsigned i=0;i<14;++i)assert(!strcmp(labels[i][0],expected[i]));
for(unsigned i=14;i<24;++i)assert(visible[i][0]);
scales_run(0,1);Op1fKey first={32,OP1F_DOWN,0,0,53,100,0,0};scales_key(&first);scales_frame(&f);assert(visible[0][3]&&!visible[7][3]);first.what=OP1F_UP;scales_key(&first);
settings=0;scales_run(0,1);Op1fKey k={32,OP1F_DOWN,0,7,60,100,0,0};scales_key(&k);scales_frame(&f);assert(visible[4][3]&&!visible[17][3]&&!visible[11][3]&&!visible[22][3]);k.what=OP1F_UP;scales_key(&k);scales_frame(&f);assert(visible[4][2]&&visible[17][0]);assert(!strcmp(heading,"fit")&&!strcmp(value,"MUTE"));f.shift=1;scales_frame(&f);assert(!strcmp(heading,"fit")&&!strcmp(value,"MUTE"));f.shift=0;scales_frame(&f);// Exact sounding pitches, including higher octaves and chord extensions.
settings=0x2100; // C major, WHITE, triad, SCALE
k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[4][3]);assert(!strcmp(menu[0][0],"chord")&&!strcmp(menu[0][1],"TRIAD")&&!strcmp(menu[3][0],"play")&&!strcmp(menu[3][1],"CHORD"));assert(!strcmp(menu[1][0],"quality")&&!strcmp(menu[1][1],"MAJ")&&!strcmp(heading,"voice")&&!strcmp(value,"ROOT"));f.shift=1;scales_frame(&f);assert(!strcmp(menu[1][0],"quality")&&!strcmp(menu[1][1],"MAJ")&&!strcmp(heading,"voice")&&!strcmp(value,"ROOT"));f.shift=0;
for(unsigned i=0;i<24;++i)assert(visible[i][2]==(i==6||i==8));
Op1fKey finger={32,OP1F_DOWN,0,11,64,100,0,0}; scales_key(&finger); scales_frame(&f); assert(visible[4][3]&&visible[6][3]&&visible[8][2]);
finger.what=OP1F_UP; scales_key(&finger); scales_frame(&f); assert(visible[6][2]&&!visible[6][3]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(!visible[i][3]);
settings=0x100;k.key=19;k.note=72;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[11][3]&&!visible[4][3]);k.what=OP1F_UP;scales_key(&k);
k.key=7;k.note=72;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(display_base==72&&visible[4][3]&&!visible[11][3]);k.what=OP1F_UP;scales_key(&k);
// Verify root, playable, muted and sounding states across both mappings.
unsigned char silent[128]={};
for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned fit=0;fit<2;++fit){
 for(int n=48;n<84;++n){int out=mapped_pitch(r,s,fit,n,60);unsigned color=key_state(out,r,s,fit,silent);
 assert(color==(out<0?0u:pc(out)==(int)r?2u:1u));}
}
settings=0x19100; // fixed major 13th, WHITE
k.key=7;k.note=60;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[4][3]&&visible[6][2]&&visible[8][2]&&visible[12][2]);
assert(!visible[0][3]&&!visible[2][3]&&!visible[11][3]);
k.what=OP1F_UP;scales_key(&k);
// Chord view mutes out-of-scale inputs, while sounding pitches override muted colors.
settings=0x22110; // fixed minor triad
scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(visible[i][0]);
assert(!strcmp(labels[0][1],"F")&&visible[2][0]);
assert(!strcmp(labels[18][3],"E")&&flats[18][1]);
k.key=7;k.note=60;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(visible[i][2]==(i==18||i==8));
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);
// C minor fixed major chord: E natural is outside the scale but still visible.
settings=0x12110;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
for(unsigned i=0;i<24;++i)assert(visible[i][2]==(i==6||i==8));
k.what=OP1F_UP;scales_key(&k);
// WHITE preference is overridden by MUTE while chords are enabled.
settings=0x22110;k.key=4;k.note=57;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[2][3]&&visible[4][2]&&visible[6][2]);
k.what=OP1F_UP;scales_key(&k);
settings=0x110;scales_frame(&f);assert(visible[15][0]&&!strcmp(labels[2][2],"A"));
k.key=7;k.note=60;

settings=0x2100;k.what=OP1F_DOWN;scales_key(&k);finger.what=OP1F_DOWN;scales_key(&finger);k.what=OP1F_UP;scales_key(&k);scales_frame(&f);assert(visible[6][3]&&visible[4][0]&&visible[8][0]);finger.what=OP1F_UP;scales_key(&finger);scales_frame(&f);assert(visible[6][0]);// VOICE visible for every fixed quality; SCALE page unchanged.
for(unsigned q=1;q<=6;++q){settings=0x2110|(q<<16);scales_frame(&f);assert(!strcmp(menu[2][0],"voice")&&!strcmp(menu[2][1],"ROOT")&&!strcmp(menu[1][0],"quality")&&!strcmp(menu[1][1],qualitynames[q]));}
settings=0x10110;scales_frame(&f);assert(!strcmp(menu[1][0],"scale")&&!strcmp(menu[1][1],"MIN"));
settings=0x1012100;scales_frame(&f);assert(!strcmp(menu[2][1],"INV1"));
k.key=7;k.note=60;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);
assert(visible[4][3]&&visible[6][2]&&visible[8][2]&&visible[11][3]);
for(unsigned i=0;i<24;++i)if(i!=4&&i!=6&&i!=8&&i!=11)assert(visible[i][0]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);
settings=0x8012100;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f); // bass C3 is offscreen, must not fold to C5
assert(visible[4][3]&&visible[6][2]&&visible[8][2]&&visible[11][0]);
assert(mini_visible[0][2]);for(unsigned i=1;i<6;++i)for(unsigned j=0;j<3;++j)assert(!mini_visible[i][j]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);for(unsigned i=0;i<6;++i)for(unsigned j=0;j<3;++j)assert(!mini_visible[i][j]);
for(int base=0;base<=127;++base){unsigned char snd[128]={},states[6];for(int n=0;n<128;++n){snd[n]=2;dot_states(states,snd,base,true);for(unsigned j=0;j<6;++j)assert(states[j]==((n<base-7&&j==0)||(n>base+16&&j==3)?2:0));dot_states(states,snd,base,false);for(unsigned j=0;j<6;++j)assert(!states[j]);snd[n]=0;}}
{unsigned char snd[128]={},states[6];snd[0]=1;snd[1]=1;snd[2]=1;snd[3]=2;snd[100]=1;snd[101]=1;dot_states(states,snd,60,true);assert(states[0]==2&&states[1]==1&&states[2]==1&&states[3]==1&&states[4]==1&&states[5]==0);}
settings=0xB012100;k.what=OP1F_DOWN;scales_key(&k);scales_frame(&f);assert(mini_visible[0][2]);
k.what=OP1F_UP;scales_key(&k);scales_frame(&f);for(unsigned i=0;i<6;++i)for(unsigned j=0;j<3;++j)assert(!mini_visible[i][j]);
f.shift=0;document=0;scales_frame(&f);assert(paints>24);puts("fallback paint test passed");puts("2880 native-document state combinations and live voicing feedback passed (mock SDK)");}
