#include <cassert>
#include <cstdio>
#include <cstring>
#include "examples/scales/find_symbol_art.h"
#include "examples/scales/scale_engine.h"
static void expect(unsigned c,unsigned q,unsigned v,const int* pitches,unsigned count){unsigned char a[MAX_TONES];assert(voiced_tones(c,q,v,60,a)==count);for(unsigned i=0;i<count;++i)assert(a[i]==pitches[i]+1);for(unsigned i=count;i<MAX_TONES;++i)assert(!a[i]);}
int main(){unsigned tests=0;for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned f=0;f<2;++f)for(int n=0;n<128;++n){int o=snap(r,s,f,n,60);assert(o>=-1&&o<=127);if(o>=0)assert(member(r,s,o));if(!f)assert(o==(member(r,s,n)?n:-1));if(f&&white_index(n)==-1000)assert(o==-1);++tests;}printf("%u scale cases passed\n",tests);
 const int examples[12][4]={{60,64,67},{64,67,72},{67,72,76},{60,67,76},{64,72,79},{67,76,84},{48,64,67},{48,60,64,67},{48,64,67,72},{48,67,72,76},{48,67,76},{60,64,67,72}};
 const unsigned ids[]={0,1,2,4,5,6,7,8,9,10,11,12};
 for(unsigned i=0;i<12;++i)expect(2,1,ids[i],examples[i],(i>=7&&i<=9)||i==11?4:3);
 const int drop2[]={55,60,64,70},drop3[]={52,60,67,70};expect(3,1,13,drop2,4);expect(3,1,14,drop3,4);
 const int qualities[6][3]={{60,64,67},{60,63,67},{60,63,66},{60,64,68},{60,62,67},{60,65,67}};for(unsigned q=1;q<=6;++q)expect(2,q,0,qualities[q-1],3);
 const int dim7[]={60,63,66,69}, hdim7[]={60,63,66,70}, hdimInv[]={63,66,70,72}, hdimDrop2[]={54,60,63,70};
 expect(3,3,0,dim7,4);expect(3,QUALITY_HDIM,0,hdim7,4);expect(3,QUALITY_HDIM,1,hdimInv,4);expect(3,QUALITY_HDIM,13,hdimDrop2,4);
 const unsigned qorder[]={1,2,3,QUALITY_HDIM,4,5,6};
 for(unsigned i=0;i<7;++i){assert(step_quality(3,1,i)==qorder[i]);assert(step_quality(3,6,-(int)i)==qorder[6-i]);}
 assert(step_quality(3,1,-100)==1&&step_quality(3,6,100)==6);
 for(unsigned c=1;c<10;++c)if(c!=3){
  for(unsigned q=1;q<=6;++q){assert(step_quality(c,q,0)==q);assert(step_quality(c,q,1)==(q<6?q+1:6));assert(step_quality(c,q,-1)==(q>1?q-1:1));}
  assert(normalize_quality(c,QUALITY_HDIM)==3);
  for(unsigned v=0;v<VOICE_COUNT;++v){int a[MAX_TONES],b[MAX_TONES];unsigned n=raw_voice(c,3,v,a),m=raw_voice(c,QUALITY_HDIM,v,b);assert(n==m);for(unsigned j=0;j<n;++j)assert(a[j]==b[j]);}
 }
 // TONES: exact octave-folded degree order, and mapping for every chord/root/MIDI input.
 const int td[]={60,64,67,72,76,79,84}, hd[]={60,63,66,70,72,75,78};
 const int white[]={60,62,64,65,67,69,71};
 for(unsigned i=0;i<7;++i){assert(tone_snap(0,2,1,white[i],60)==td[i]);assert(tone_snap(0,3,7,white[i],60)==hd[i]);}
 int ext[MAX_TONES];unsigned ex=tone_degrees(9,1,ext);const int exexpected[]={0,2,4,5,7,9,10};
 assert(ex==7);for(unsigned i=0;i<ex;++i)assert(ext[i]==exexpected[i]);
 unsigned tonecases=0;
 for(unsigned c=1;c<10;++c)for(unsigned q=1;q<=(c==3?7:6);++q)for(unsigned root=0;root<12;++root){
  int intervals[MAX_TONES],steps[MAX_TONES];unsigned n=base_intervals(c,q,intervals),m=tone_degrees(c,q,steps);
  unsigned expected=0,actual=0;for(unsigned i=0;i<n;++i)expected|=1u<<pc(intervals[i]);
  for(unsigned i=0;i<m;++i){assert(steps[i]>=0&&steps[i]<12);if(i)assert(steps[i]>steps[i-1]);actual|=1u<<steps[i];}assert(actual==expected);
  for(int anchor=0;anchor<128;anchor+=12){
   int last=-1;
   for(int pitch=0;pitch<128;++pitch){int out=tone_snap(root,c,q,pitch,anchor);
    assert(out>=-1&&out<=127);
    if(white_index(pitch)==-1000)assert(out==-1);
    if(out>=0){assert(expected&(1u<<pc(out-(int)root)));assert(out>last);last=out;}
    ++tonecases;
   }
  }
 }
 printf("%u TONES mapping cases passed\n",tonecases);
 // FIND: canonical exact pitch-class recognition and bass-prioritized ambiguity.
 FindMatch matches[MAX_FIND_MATCHES];
 auto mask_of=[](unsigned a,unsigned b,unsigned c,unsigned d){return (1u<<a)|(1u<<b)|(1u<<c)|(1u<<d);};
 unsigned c6=mask_of(0,4,7,9);
 assert(recognize_chords(c6,0,matches)==2&&matches[0].root==0&&matches[0].chord==4&&matches[0].quality==1&&matches[1].root==9&&matches[1].chord==3&&matches[1].quality==2);
 assert(recognize_chords(c6,9,matches)==2&&matches[0].root==9&&matches[1].root==0);
 assert(recognize_chords(mask_of(0,3,6,10),0,matches)>=1&&matches[0].root==0&&matches[0].chord==3&&matches[0].quality==QUALITY_HDIM);
 assert(recognize_chords(mask_of(0,3,6,9),0,matches)==4&&matches[0].chord==3&&matches[0].quality==3);
 assert(!recognize_chords(0,12,matches)&&!recognize_chords(3,0,matches)&&!recognize_chords(7,0,matches));
 // Independent expected root coverage for all generated non-dyad templates.
 bool valid_roots[4096][12]={};
 for(unsigned c=2;c<10;++c)for(unsigned q=1;q<=(c==3?7:6);++q)for(unsigned r=0;r<12;++r){
  int a[MAX_TONES];unsigned n=base_intervals(c,q,a),mask=0;for(unsigned i=0;i<n;++i)mask|=1u<<pc((int)r+a[i]);valid_roots[mask][r]=true;
 }
 struct LabelCase { FindMatch match; const char* text; };
 const LabelCase labels[]={{{9,2,5},"Asus2"},{{1,5,1},"DbM7"},{{0,3,7},"Ch7"},{{9,3,2},"Am7"},{{0,3,3},"Co7"},{{0,5,2},"CmM7"},{{0,2,3},"Co"},{{0,5,3},"CoM7"},{{0,7,3},"Coadd9"}};
 for(const auto& item:labels){char label[16];chord_symbol(item.match,label);assert(!strcmp(label,item.text));}
 unsigned findcases=0,max_matches=0;
 for(unsigned mask=1;mask<4096;++mask)for(unsigned bass=0;bass<12;++bass)if(mask&(1u<<bass)){
  unsigned n=recognize_chords(mask,bass,matches),expected=0,seen=0;
  for(unsigned r=0;r<12;++r)if(valid_roots[mask][r])++expected;
  assert(n==expected&&n<=4);if(n>max_matches)max_matches=n;
  for(unsigned i=0;i<n;++i){
   const FindMatch& m=matches[i];assert(valid_roots[mask][m.root]&&!(seen&(1u<<m.root)));seen|=1u<<m.root;
   if(i)assert(pc((int)m.root-(int)bass)>pc((int)matches[i-1].root-(int)bass));
   char label[16];chord_symbol(m,label);unsigned len=strlen(label);assert(len>0&&len<=10);
   for(unsigned j=0;j<len;++j){
    unsigned found=0,bitmap=0;
    for(unsigned k=0;k<SYMBOL_POSITIONS;++k)if(symbol_positions[k].size==symbol_size(len)&&symbol_positions[k].offset==2*(int)j-(int)len+1&&symbol_positions[k].letter==label[j])++found;
    for(unsigned k=0;k<SYMBOL_BITMAPS;++k)if(symbol_bitmaps[k].letter==label[j])++bitmap;
    assert(found==1&&bitmap==1);
   }
   int a[MAX_TONES];unsigned count=base_intervals(m.chord,m.quality,a),actual=0;
   for(unsigned j=0;j<count;++j)actual|=1u<<pc((int)m.root+a[j]);assert(actual==mask);
  }
  if(valid_roots[mask][bass])assert(n&&matches[0].root==bass);
  ++findcases;
 }
 assert(max_matches==4);printf("%u exhaustive FIND chord-matching cases passed (maximum %u interpretations)\n",findcases,max_matches);
 unsigned cases=0, menus=0;
 for(unsigned c=1;c<10;++c)for(unsigned q=1;q<=(c==3?QUALITY_HDIM:6);++q){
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
