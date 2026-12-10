#include <cassert>
#include <cstdio>
#include "examples/scales/arp_engine.h"
int main(){
 ArpPool p; p.clear();p.add(68,90);p.add(61,100);p.add(65,80);p.add(61,1);assert(p.size==3&&p.velocity[60]==100);
 const unsigned expected[4][8]={{61,65,68,61,65,68,61,65},{68,65,61,68,65,61,68,65},{61,65,68,65,61,65,68,65},{61,65,68,68,65,61,61,65}};
 ArpState a; for(unsigned d=0;d<4;++d){a.reset();for(unsigned i=0;i<8;++i)assert(a.next(p,d)==expected[d][i]);}
 a.reset();for(unsigned i=0;i<12;++i)assert(a.next(p,5)==p.order[i%3]);
 a.reset();for(unsigned i=0;i<10000;++i){unsigned n=a.next(p,4);assert(n&&p.velocity[n-1]);}
 for(unsigned r=1;r<10;++r)for(unsigned g=0;g<3;++g){unsigned percent=g==0?25:g==1?55:100;assert(gate_ticks(r,g)==periods[r]*percent/100);}
 ArpPool one;one.clear();one.add(128,127); for(unsigned d=0;d<6;++d){a.reset();for(int i=0;i<5;++i)assert(a.next(one,d)==128);}
 printf("Arp direction, order, random membership, deduplication, single-note and gate tests passed\n");
}
