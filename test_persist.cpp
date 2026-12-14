#include <cassert>
#include <cstdio>
#include <cstring>
#define SCALES_PERSIST_TEST
#include "examples/scales/scales.cpp"
extern "C" const Op1fCard op1f_card_scales={};
int op1f_note_on(const Op1fCard*,unsigned,unsigned,unsigned){return 1;}
void op1f_note_off(const Op1fCard*,unsigned,unsigned){}
static unsigned diskfile[4],writes,reads;static bool exists,fail;
int op1f_read(const Op1fCard*,unsigned,const char*,void* b,unsigned n){++reads;if(!exists)return -1;assert(n==16);memcpy(b,diskfile,n);return n;}
int op1f_write(const Op1fCard*,unsigned,const char*,const void* b,unsigned n){++writes;if(fail)return -6;assert(n==16);memcpy(diskfile,b,n);exists=true;return n;}
int main(){Op1fFrame f={40,0,0};assert(settings==0x10100);scales_frame(&f);assert(reads==1&&writes==0);settings=0x80290a1;assert(valid_settings(settings));f.ms=100;scales_frame(&f);f.ms=849;scales_frame(&f);assert(writes==0);f.ms=850;scales_frame(&f);assert(writes==1&&diskfile[2]==0);f.ms=900;scales_frame(&f);assert(writes==1);loaded=false;settings=0x10100;scales_frame(&f);assert(settings==0x80290a1);settings=0x10100;f.disk=1;f.ms=2000;scales_frame(&f);assert(writes==1);f.disk=0;scales_frame(&f);f.ms=2750;fail=true;scales_frame(&f);assert(writes==2);fail=false;f.ms=3500;scales_frame(&f);assert(writes==3);settings=0x10110;f.popup=1;scales_frame(&f);assert(writes==4);diskfile[2]=0x2255;diskfile[3]=diskfile[0]^diskfile[1]^diskfile[2]^0x9e3779b9u;loaded=false;settings=0x10100;scales_frame(&f);assert(settings==0x10110);diskfile[3]^=1;loaded=false;settings=0x10100;scales_frame(&f);assert(settings==0x10100);puts("Persistence: default, debounce, restore, USB exclusion, retry, popup flush and corrupt file rejection passed");}
