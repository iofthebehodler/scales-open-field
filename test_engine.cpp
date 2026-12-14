#include <cassert>
#include <cstdio>
#include "examples/scales/scale_engine.h"
static void expect(unsigned c,unsigned q,unsigned v,const int* pitches,unsigned count){unsigned char a[MAX_TONES];assert(voiced_tones(c,q,v,60,a)==count);for(unsigned i=0;i<count;++i)assert(a[i]==pitches[i]+1);for(unsigned i=count;i<MAX_TONES;++i)assert(!a[i]);}
int main(){unsigned tests=0;for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned f=0;f<2;++f)for(int n=0;n<128;++n){int o=snap(r,s,f,n,60);assert(o>=-1&&o<=127);if(o>=0)assert(member(r,s,o));if(!f)assert(o==(member(r,s,n)?n:-1));if(f&&white_index(n)==-1000)assert(o==-1);++tests;}printf("%u scale cases passed\n",tests);
 const int examples[12][4]={{60,64,67},{64,67,72},{67,72,76},{60,67,76},{64,72,79},{67,76,84},{48,64,67},{48,60,64,67},{48,64,67,72},{48,67,72,76},{48,67,76},{60,64,67,72}};
 const unsigned ids[]={0,1,2,4,5,6,7,8,9,10,11,12};
 for(unsigned i=0;i<12;++i)expect(2,1,ids[i],examples[i],(i>=7&&i<=9)||i==11?4:3);
 const int drop2[]={55,60,64,70},drop3[]={52,60,67,70};expect(3,1,13,drop2,4);expect(3,1,14,drop3,4);
 const int qualities[6][3]={{60,64,67},{60,63,67},{60,63,66},{60,64,68},{60,62,67},{60,65,67}};for(unsigned q=1;q<=6;++q)expect(2,q,0,qualities[q-1],3);
 unsigned cases=0, menus=0;
 for(unsigned c=1;c<10;++c)for(unsigned q=1;q<=6;++q){
  int base[MAX_TONES];unsigned n=base_intervals(c,q,base);unsigned mask=0;for(unsigned i=0;i<n;++i)mask|=1u<<pc(base[i]);
  unsigned prior=0;assert(voice_available(c,q,0));
  for(unsigned v=0;v<VOICE_COUNT;++v)if(voice_available(c,q,v)){
   if(v){assert(step_voice(c,q,prior,1)==v);assert(step_voice(c,q,v,-1)==prior);}prior=v;++menus;
   int a[MAX_TONES];unsigned m=raw_voice(c,q,v,a);unsigned vm=0;for(unsigned i=0;i<m;++i){vm|=1u<<pc(a[i]);if(i)assert(a[i]>a[i-1]);}assert(vm==mask);
   for(int root=0;root<128;++root){unsigned char out[MAX_TONES];unsigned k=voiced_tones(c,q,v,root,out),j=0;for(unsigned i=0;i<m;++i){int p=root+a[i];if(p>=0&&p<=127){assert(j<k&&out[j]==p+1);++j;}}assert(k==j);for(;j<MAX_TONES;++j)assert(!out[j]);++cases;}
  }assert(step_voice(c,q,prior,100)==prior);assert(step_voice(c,q,prior,-100)==0);
 }
 assert(!voice_available(1,1,2)&&!voice_available(1,1,4)&&!voice_available(2,1,13));
 assert(voice_available(9,1,3)&&voice_available(9,1,8));
 unsigned char a[MAX_TONES];assert(voiced_tones(9,1,8,60,a)==8);
 printf("%u context-sensitive menu entries, %u voicing/MIDI cases passed\n",menus,cases);
}
