#include <cassert>
#include <cstdio>
#include <cstring>
#define SCALES_RENDER_TEST
#include "examples/scales/scales.cpp"
extern "C" const Op1fCard op1f_card_scales={};
int op1f_note_on(const Op1fCard*,unsigned,unsigned,unsigned){return 1;}
void op1f_note_off(const Op1fCard*,unsigned,unsigned){}
static bool visible[24][5];static char labels[24][4][8];static bool flats[24][2],rootflat;
static unsigned paints; static char heading[16], value[16], dual[5][16];
void op1f_paint_text(void*,int,int,const char*,unsigned,int){++paints;}
void op1f_paint_box(void*,int,int,int,int,unsigned){++paints;}
void* op1f_picture(const Op1fCard*,const char*){return (void*)1;}
void* op1f_node(void*,const char* id){if(id[0]=='v')return &rootflat; if(id[2]=='f'||id[2]=='g')return &flats[id[1]-'a'][id[2]=='g'];return &visible[id[1]-'a'][id[2]-'0'];}
void op1f_show(void* part,int on){*(bool*)part=on;}
int op1f_text_set(void*,const char* id,const char* t,int width,unsigned align){assert(width>0&&align==OP1F_CENTRE);const char* ids[]={"hm0","hm1","hf0","hf1","hs"};for(int i=0;i<5;++i)if(!strcmp(id,ids[i]))strcpy(dual[i],t);if(!strcmp(id,"l2"))strcpy(heading,t);if(!strcmp(id,"v2"))strcpy(value,t);if(id[0]=='k'){assert(strlen(t)<8);strcpy(labels[id[1]-'a'][id[2]=='t'?1:id[2]=='e'?2:id[2]=='u'?3:0],t);}return 1;}
static void verify(){for(unsigned i=0;i<24;++i){unsigned n=0;for(unsigned j=0;j<5;++j)n+=visible[i][j];assert(n==1);assert((!!labels[i][0][0]+!!labels[i][1][0]+!!labels[i][2][0]+!!labels[i][3][0])==!visible[i][0]);}}
int main(){Op1fFrame f={40,&op1f_card_scales,(void*)1};
for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned fit=0;fit<5;++fit)for(unsigned ch=0;ch<4;++ch){settings=r|(s<<4)|(fit<<8)|(ch<<12);scales_frame(&f);verify();}
page=1;for(unsigned r=0;r<10;++r)for(unsigned d=0;d<6;++d)for(unsigned g=0;g<3;++g)for(unsigned o=0;o<4;++o){arp_settings=r|(d<<4)|(g<<8)|(o<<12);scales_frame(&f);verify();}
settings=10|(9<<4);page=0;scales_frame(&f);assert(visible[0][1]&&visible[2][2]&&visible[18][3]);assert(!strcmp(labels[2][1],"F"));assert(!strcmp(labels[18][2],"B")&&flats[18][0]);
settings=0;arp_settings=0x100;scales_run(0,1);Op1fKey k={32,OP1F_DOWN,0,7,60,100,0,0};scales_key(&k);scales_frame(&f);assert(visible[0][4]&&visible[14][4]);k.what=OP1F_UP;scales_key(&k);scales_frame(&f);assert(visible[0][3]&&visible[14][2]);assert(!heading[0]&&!strcmp(dual[0],"mode")&&!dual[1][0]&&!dual[2][0]&&!strcmp(dual[3],"fit")&&!strcmp(dual[4],"/")&&!strcmp(value,"SCALE"));f.shift=1;scales_frame(&f);assert(!heading[0]&&!dual[0][0]&&!strcmp(dual[1],"mode")&&!strcmp(dual[2],"fit")&&!dual[3][0]&&!strcmp(value,"NEAR"));f.shift=0;scales_frame(&f);assert(!heading[0]&&!strcmp(dual[0],"mode")&&!strcmp(dual[3],"fit"));page=1;f.shift=1;scales_frame(&f);assert(!strcmp(heading,"length"));for(int i=0;i<5;++i)assert(!dual[i][0]);page=0;f.shift=0;document=0;scales_frame(&f);assert(paints>24);puts("fallback paint test passed");puts("3600 native-document state combinations and live feedback passed (mock SDK)");}
