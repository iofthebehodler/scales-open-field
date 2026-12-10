#include <cassert>
#include <cstdio>
#include <vector>
#include "examples/scales/scales.cpp"
extern "C" const Op1fCard op1f_card_scales={};
static bool sounding[128];static std::vector<int> events;
int op1f_note_on(const Op1fCard*,unsigned n,unsigned v,unsigned){assert(n<128&&v&&v<128&&!sounding[n]);sounding[n]=true;events.push_back(n+1);return 1;}
void op1f_note_off(const Op1fCard*,unsigned n,unsigned){assert(n<128&&sounding[n]);sounding[n]=false;events.push_back(-int(n+1));}
void key(int k,unsigned n,bool down){Op1fKey e={32,down?1u:3u,0,k,n,down?100u:0u,0,0};assert(scales_key(&e));}
void ticks(unsigned n){Op1fTick t={32,0,0,0,12000,0,0,0};for(unsigned i=0;i<n;++i)scales_tick(&t);}
int main(){assert(settings==0x400);settings=0;scales_run(0,1);key(7,60,true);key(8,61,true);assert(events.size()==1&&sounding[60]);key(7,60,false);assert(sounding[60]);key(8,61,false);assert(!sounding[60]);
 Op1fInput e={36,1,54,0,0,0,0,1};assert(scales_input(&e)&&page==1);e.what=4;e.key=0;e.turn=5*1024;assert(scales_input(&e)&&(arp_settings&15)==5);
 settings=0x2000;events.clear();key(7,60,true);assert(events.empty());ticks(1);assert(sounding[60]);ticks(12);assert(sounding[60]);ticks(1);assert(!sounding[60]);ticks(11);assert(sounding[64]);ticks(24);assert(sounding[67]);key(7,60,false);ticks(1);assert(!sounding[67]);
 // Direct notes held during arp activation must not be cut by arp output.
 settings=0;arp_settings=0x100;key(7,60,true);arp_settings=0x105;key(8,61,true);ticks(1);assert(sounding[60]);key(8,61,false);ticks(1);assert(sounding[60]);key(7,60,false);assert(!sounding[60]);
 key(7,60,true);ticks(1);assert(sounding[60]);arp_settings=0x100;ticks(1);assert(!sounding[60]);key(7,60,false);ticks(1);
 page=0;settings=0;arp_settings=0x100; e.what=4;e.key=2;e.turn=1024;e.shift=0;assert(scales_input(&e)&&((settings>>16)&15)==1&&((settings>>8)&15)==0);e.shift=1;assert(scales_input(&e)&&((settings>>8)&15)==1&&((settings>>16)&15)==1); e.shift=0;e.key=3;e.turn=9*1024;assert(scales_input(&e)&&((settings>>12)&15)==9);key(7,60,true);assert(sounding[60]&&sounding[64]&&sounding[67]&&sounding[70]&&sounding[74]&&sounding[77]&&sounding[81]);key(7,60,false);for(bool x:sounding)assert(!x);arp_settings=0x105;key(7,60,true);const unsigned expected[]={60,64,67,70,74,77,81};for(unsigned i=0;i<7;++i){ticks(i?24:1);assert(sounding[expected[i]]);}key(7,60,false);ticks(1);for(bool x:sounding)assert(!x);
 printf("Mock SDK integration: direct ownership, encoder page/rate, chord arp timing, release, mixed mode and disable passed\n");}
