#include <cassert>
#include <cstdio>
#include "examples/scales/scale_engine.h"
int main(){unsigned tests=0;for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned f=0;f<5;++f)for(int n=0;n<128;++n){int o=snap(r,s,f,n,60); assert(o>=-1&&o<=127); if(o>=0)assert(member(r,s,o)); if(f<3 && member(r,s,n))assert(o==n); if(f==1&&o>=0)assert(o<=n); if(f==2&&o>=0)assert(o>=n); if(f==3)assert(o==(member(r,s,n)?n:-1)); if(f==4&&white_index(n)==-1000)assert(o==-1); ++tests;} assert(snap(0,0,0,61,60)==60); assert(snap(0,0,2,61,60)==62); assert(snap(2,0,4,60,60)==62); printf("%u scale cases passed\n",tests); unsigned cases=0;
for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned f=0;f<5;++f)for(unsigned c=0;c<4;++c)for(int n=0;n<128;++n){unsigned char a[MAX_TONES]; unsigned k=chord_tones(r,s,f,c,n,60,a); int b=snap(r,s,f,n,60); assert(k<=c+1); assert((k==0)==(b<0)); if(k)assert(a[0]==b+1); int expected=b; for(unsigned i=0;i<k;++i){assert(a[i]==expected+1); if(i+1<k){for(int j=0;j<2;++j){do{++expected;}while(!member(r,s,expected));}}} for(unsigned i=k;i<4;++i)assert(a[i]==0); if(k&&k<c+1){for(int j=0;j<2;++j){do{++expected;}while(!member(r,s,expected));}assert(expected>127);} ++cases;}
unsigned char a[MAX_TONES]; assert(chord_tones(0,0,0,3,60,60,a)==4); assert(a[0]==61&&a[1]==65&&a[2]==68&&a[3]==72); assert(chord_tones(0,0,0,3,67,60,a)==4); assert(a[0]==68&&a[1]==72&&a[2]==75&&a[3]==78); printf("%u chord cases passed\n",cases);
 const unsigned char sizes[]={1,2,3,4,4,4,5,4,6,7}; unsigned extra=0;
 for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned f=0;f<5;++f)for(unsigned c=0;c<10;++c)for(unsigned q=0;q<7;++q)for(int n=0;n<128;++n){unsigned char x[MAX_TONES];unsigned k=chord_tones(r,s,f,c,n,60,x,q);int b=snap(r,s,f,n,60);assert(k<=sizes[c]);assert((k==0)==(b<0));if(k)assert(x[0]==b+1);for(unsigned i=0;i<k;++i){assert(x[i]>=1&&x[i]<=128);for(unsigned j=0;j<i;++j)assert(x[i]!=x[j]);}for(unsigned i=k;i<MAX_TONES;++i)assert(x[i]==0);++extra;}
 const unsigned char triads[6][3]={{61,65,68},{61,64,68},{61,64,67},{61,65,69},{61,63,68},{61,66,68}};
 for(unsigned q=1;q<=6;++q){assert(chord_tones(0,0,0,2,60,60,a,q)==3);for(unsigned j=0;j<3;++j)assert(a[j]==triads[q-1][j]);}
 const unsigned char expected[6][7]={{61,65,68,70},{61,65,68,72},{61,65,68,71,75},{61,65,68,75},{61,65,68,71,75,78},{61,65,68,71,75,78,82}};
 for(unsigned c=4;c<10;++c){assert(chord_tones(0,0,0,c,60,60,a,1)==sizes[c]);for(unsigned j=0;j<sizes[c];++j)assert(a[j]==expected[c-4][j]);}
 printf("%u expanded chord combinations passed\n",extra);
}
