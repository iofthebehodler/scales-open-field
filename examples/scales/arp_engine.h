#pragma once
// Pitch+1 throughout; zero means silence. No dynamic allocation or runtime division.
static const char* const rate_names[]={"OFF","1/4","1/4T","1/8","1/8T","1/16","1/16T","1/32","1/32T","1/64"};
static const char* const dir_names[]={"UP","DOWN","UP/DN","U/R/D","RAND","ORDER"};
static const char* const gate_names[]={"STAC","NORM","LEG"};
static const char* const range_names[]={"1 OCT","2 OCT","3 OCT","4 OCT"};
static const unsigned char periods[]={0,96,64,48,32,24,16,12,8,6};
static unsigned gate_ticks(unsigned rate,unsigned length) {
    static const unsigned char gates[3][10]={{0,24,16,12,8,6,4,3,2,1},{0,52,35,26,17,13,8,6,4,3},{0,96,64,48,32,24,16,12,8,6}};
    return gates[length][rate];
}
struct ArpPool {
    unsigned char velocity[128],order[128]; unsigned size;
    void clear(){size=0;for(unsigned i=0;i<128;++i)velocity[i]=0;}
    void add(unsigned n,unsigned v){if(n && n<=128 && v && !velocity[n-1]){velocity[n-1]=(unsigned char)v;order[size++]=(unsigned char)n;}}
    unsigned beyond(int last,bool down) const {
        for(int n=last+(down?-1:1);n>=1 && n<=128;n+=down?-1:1) if(velocity[n-1])return (unsigned)n;
        return 0;
    }
    unsigned end(bool top) const {return beyond(top?129:0,top);}
};
struct ArpState {
    unsigned wait,gate,sounding,last,falling,index,seed;
    void reset(){wait=gate=sounding=last=falling=index=0;seed=1234567;}
    unsigned next(const ArpPool& p,unsigned dir){
        if(!p.size)return 0;
        unsigned n=0;
        if(dir==4){seed=seed*1664525u+1013904223u;n=p.order[((seed>>16)*p.size)>>16];}
        else if(dir==5){if(index>=p.size)index=0;n=p.order[index++];}
        else if(!last){falling=0;n=p.end(dir==1);}
        else if(dir<2){n=p.beyond((int)last,dir==1);if(!n)n=p.end(dir==1);}
        else {n=p.beyond((int)last,falling!=0);if(!n){falling^=1;if(dir==3)n=p.end(falling!=0);else n=p.beyond((int)last,falling!=0);if(!n)n=p.end(false);}}
        last=n;return n;
    }
};
