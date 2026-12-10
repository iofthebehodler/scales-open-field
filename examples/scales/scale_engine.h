#pragma once
// Musical tables and behavior adapted from MartinfraDD/scales (MIT, Open-XY contributors).
struct Scale { const char* name; const char* shortname; int count; int steps[7]; };
static const Scale scales[]={
 {"MAJOR","MAJ",7,{0,2,4,5,7,9,11}}, {"MINOR","MIN",7,{0,2,3,5,7,8,10}},
 {"DORIAN","DOR",7,{0,2,3,5,7,9,10}}, {"PHRYGIAN","PHR",7,{0,1,3,5,7,8,10}},
 {"LYDIAN","LYD",7,{0,2,4,6,7,9,11}}, {"MIXOLYDIAN","MIX",7,{0,2,4,5,7,9,10}},
 {"LOCRIAN","LOC",7,{0,1,3,5,6,8,10}}, {"HARMONIC MINOR","HMIN",7,{0,2,3,5,7,8,11}},
 {"MELODIC MINOR","MMIN",7,{0,2,3,5,7,9,11}}, {"MAJOR PENTATONIC","PENT",5,{0,2,4,7,9}},
 {"MINOR PENTATONIC","MPENT",5,{0,3,5,7,10}}, {"BLUES","BLUES",6,{0,3,5,6,7,10}} };
static const char* const names[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
static const char* const fitnames[]={"NEAR","DOWN","UP","MUTE","WHITE"};
static int pc(int x) { while(x<0)x+=12; while(x>=12)x-=12; return x; }
static bool member(unsigned root,unsigned scale,int n) {
 int p=pc(n-(int)root); for(int i=0;i<scales[scale].count;++i) if(scales[scale].steps[i]==p)return true; return false;
}
static int white_index(int n) {
 static const int index[]={0,-1,1,-1,2,3,-1,4,-1,5,-1,6};
 int oct=0; while(n<0){n+=12;--oct;} while(n>=12){n-=12;++oct;}
 return index[n]<0 ? -1000 : oct*7+index[n];
}
static int snap(unsigned root,unsigned scale,unsigned fit,int n,int anchor) {
 if(fit==4) {
   int w=white_index(n); if(w==-1000)return -1;
   int c=anchor-pc(anchor); int base=c+pc((int)root+6)-6;
   int d=w-white_index(c), count=scales[scale].count;
   while(d<0){d+=count;base-=12;} while(d>=count){d-=count;base+=12;}
   int out=base+scales[scale].steps[d]; return out>=0&&out<=127?out:-1;
 }
 if(member(root,scale,n))return n;
 if(fit==3)return -1;
 for(int d=1;d<12;++d){
  if(fit!=2 && n-d>=0 && member(root,scale,n-d))return n-d;
  if(fit!=1 && n+d<=127 && member(root,scale,n+d))return n+d;
 }
 return -1;
}

static const char* const chordnames[]={"OFF","3RD","TRIAD","7TH","6TH","MAJ7","9TH","ADD9","11TH","13TH"};
// Stack every second scale degree, including across octave boundaries.
// Output uses pitch+1, zero for empty, as in the validated v2 ownership table.
static unsigned legacy_tones(unsigned root,unsigned scale,unsigned fit,unsigned chord,int n,int anchor,unsigned char* out) {
 for(unsigned i=0;i<4;++i)out[i]=0;
 int base=snap(root,scale,fit,n,anchor);
 if(base<0)return 0;
 const Scale& sc=scales[scale];
 int step=0; while(step<sc.count && sc.steps[step]!=pc(base-(int)root))++step;
 if(step==sc.count)return 0;
 int origin=base-sc.steps[step];
 unsigned count=0;
 for(unsigned i=0;i<=chord && i<4;++i){
   int d=step+2*(int)i, oct=0;
   while(d>=sc.count){d-=sc.count;++oct;}
   int pitch=origin+12*oct+sc.steps[d];
   if(pitch>=0&&pitch<=127)out[count++]=(unsigned char)(pitch+1);
 }
 return count;
}

static const unsigned MAX_TONES=7;
static const char* const qualitynames[]={"SCALE","MAJ","MIN","DIM","AUG","SUS2","SUS4"};
static unsigned chord_tones(unsigned root,unsigned scale,unsigned fit,unsigned chord,int n,int anchor,unsigned char* out,unsigned quality=0) {
 for(unsigned i=0;i<MAX_TONES;++i)((volatile unsigned char*)out)[i]=0;
 if(!quality && chord<4)return legacy_tones(root,scale,fit,chord,n,anchor,out);
 int base=snap(root,scale,fit,n,anchor); if(base<0)return 0;
 const Scale& sc=scales[scale]; int degree=0; while(degree<sc.count && sc.steps[degree]!=pc(base-(int)root))++degree;
 static const unsigned char degrees[10][7]={{0},{0,2},{0,2,4},{0,2,4,6},{0,2,4,5},{0,2,4,6},{0,2,4,6,8},{0,2,4,8},{0,2,4,6,8,10},{0,2,4,6,8,10,12}};
 static const unsigned char sizes[]={1,2,3,4,4,4,5,4,6,7};
 static const unsigned char thirds[]={4,4,3,3,4,2,5}, fifths[]={7,7,7,6,8,7,7};
 unsigned count=0;
 for(unsigned i=0;i<sizes[chord];++i){int d=degrees[chord][i], interval=0;
  if(!quality){int k=degree+d, oct=0;while(k>=sc.count){k-=sc.count;++oct;}interval=12*oct+sc.steps[k]-sc.steps[degree];}
  else {switch(d){case 2:interval=thirds[quality];break;case 4:interval=fifths[quality];break;case 5:interval=9;break;case 6:interval=quality==3?9:10;break;case 8:interval=14;break;case 10:interval=17;break;case 12:interval=21;break;}}
  // Named extensions use conventional semitone intervals, even in DIAT mode.
  if(chord>=4){if(d==5)interval=9; if(d==6)interval=chord==5?11:10; if(d==8)interval=14; if(d==10)interval=17; if(d==12)interval=21;}
  if(base+interval<=127){bool dup=false;for(unsigned j=0;j<count;++j)if(out[j]==base+interval+1)dup=true;if(!dup)out[count++]=(unsigned char)(base+interval+1);}
 }
 return count;
}
