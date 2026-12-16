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
static const char* const fitnames[]={"MUTE","WHITE"};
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
 if(fit==1) {
   int w=white_index(n); if(w==-1000)return -1;
   int c=anchor-pc(anchor); int base=c+pc((int)root+6)-6;
   int d=w-white_index(c), count=scales[scale].count;
   while(d<0){d+=count;base-=12;} while(d>=count){d-=count;base+=12;}
   int out=base+scales[scale].steps[d]; return out>=0&&out<=127?out:-1;
 }
 return fit==0 && member(root,scale,n) ? n : -1;
}

static const char* const chordnames[]={"OFF","3RD","TRIAD","7TH","6TH","MAJ7","9TH","ADD9","11TH","13TH"};
// Chord voicings are generated as signed semitone offsets, before MIDI clipping.
// One extra slot permits bass/root doubling of a full 13th chord.
static const unsigned MAX_TONES=8;
static const char* const qualitynames[]={"MAJ","MAJ","MIN","DIM","AUG","SUS2","SUS4","HDIM"};
// Keep legacy stored IDs 0–6 stable. HDIM is ID 7, shown after DIM only for 7TH.
static const unsigned QUALITY_HDIM=7;
static unsigned normalize_quality(unsigned chord,unsigned quality) {
 return quality==QUALITY_HDIM && chord!=3 ? 3 : quality;
}
static unsigned step_quality(unsigned chord,unsigned quality,int delta) {
 static const unsigned char order[]={1,2,3,QUALITY_HDIM,4,5,6};
 if(chord!=3) {
  int q=(int)normalize_quality(chord,quality);
  q+=delta;
  return q<1?1:q>6?6:(unsigned)q;
 }
 int i=0;
 while(i<6 && order[i]!=quality)++i;
 if(!quality)i=-1;
 i+=delta;
 return order[i<0?0:i>6?6:i];
}
static const char* const voicenames[]={"ROOT","INV1","INV2","INV3","OPEN","OPEN1","OPEN2","LOW","BASS","BASS1","BASS2","WIDE","DBL","DROP2","DROP3"};
static const unsigned VOICE_COUNT=15;
static unsigned base_intervals(unsigned chord,unsigned quality,int* a) {
 static const unsigned char degrees[10][7]={{0},{0,2},{0,2,4},{0,2,4,6},{0,2,4,5},{0,2,4,6},{0,2,4,6,8},{0,2,4,8},{0,2,4,6,8,10},{0,2,4,6,8,10,12}};
 static const unsigned char sizes[]={1,2,3,4,4,4,5,4,6,7};
 static const unsigned char thirds[]={4,4,3,3,4,2,5,3}, fifths[]={7,7,7,6,8,7,7,6};
 quality=normalize_quality(chord,quality);
 unsigned n=sizes[chord];
 for(unsigned i=0;i<n;++i){int v=0;switch(degrees[chord][i]){case 2:v=thirds[quality];break;case 4:v=fifths[quality];break;case 5:v=9;break;case 6:v=chord==5?11:(chord==3&&quality==3?9:10);break;case 8:v=14;break;case 10:v=17;break;case 12:v=21;break;}a[i]=v;}
 return n;
}
// TONES uses the distinct pitch classes of the unvoiced chord, in ascending
// order relative to its root. Extensions fold into their pitch class before
// repeating each octave. Physical C anchors the first degree, as in WHITE.
static unsigned tone_degrees(unsigned chord,unsigned quality,int* steps) {
 int intervals[MAX_TONES];unsigned n=base_intervals(chord,quality,intervals);
 unsigned mask=0;for(unsigned i=0;i<n;++i)mask|=1u<<pc(intervals[i]);
 unsigned count=0;for(int i=0;i<12;++i)if(mask&(1u<<i))steps[count++]=i;
 return count;
}
static int tone_snap(unsigned root,unsigned chord,unsigned quality,int note,int anchor) {
 int w=white_index(note);if(w==-1000)return -1;
 int steps[MAX_TONES];int count=(int)tone_degrees(chord,quality,steps);
 int c=anchor-pc(anchor),base=c+pc((int)root+6)-6,d=w-white_index(c);
 while(d<0){d+=count;base-=12;}while(d>=count){d-=count;base+=12;}
 int out=base+steps[d];return out>=0&&out<=127?out:-1;
}
// FIND compares exact pitch-class sets. Equal inversions and octave doublings
// collapse to one interpretation per root. Prefer conventional seventh names
// over sixth aliases (notably DIM 6TH and DIM 7TH).
struct FindMatch { unsigned char root,chord,quality; };
static const unsigned MAX_FIND_MATCHES=12;
// Conventional compact spelling for FIND labels, preserving case (m versus M).
// Internal single-byte glyph tokens o and h render ° and ø, respectively.
static void chord_symbol(const FindMatch& match,char* out) {
 static const char* const roots[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
 static const char* const suffixes[10][8]={
 {"","","","","","","",""},
 {"","","","","","","",""},
 {"","","m","o","aug","sus2","sus4",""},
 {"","7","m7","o7","7#5","7sus2","7sus4","h7"},
 {"","6","m6","o7","6#5","6sus2","6sus4",""},
 {"","M7","mM7","oM7","M7#5","M7sus2","M7sus4",""},
 {"","9","m9","m9b5","9#5","9sus2","9sus4",""},
 {"","add9","madd9","oadd9","augadd9","sus2add9","sus4add9",""},
 {"","11","m11","m11b5","11#5","11sus2","11sus4",""},
 {"","13","m13","m13b5","13#5","13sus2","13sus4",""},
 };
 unsigned n=0;const char* r=roots[match.root];while(*r)out[n++]=*r++;
 const char* t=suffixes[match.chord][match.quality];while(*t)out[n++]=*t++;
 out[n]=0;
}
static unsigned chord_mask(unsigned chord,unsigned quality) {
 int a[MAX_TONES];unsigned n=base_intervals(chord,quality,a),mask=0;
 for(unsigned i=0;i<n;++i)mask|=1u<<pc(a[i]);
 return mask;
}
static unsigned recognize_chords(unsigned mask,unsigned bass,FindMatch* out) {
 if(!mask||bass>=12||!(mask&(1u<<bass)))return 0;
 // Fewer than three distinct pitch classes are intervals, not FIND chords.
 unsigned count=0;for(unsigned p=0;p<12;++p)if(mask&(1u<<p))++count;
 if(count<3)return 0;
 static const unsigned char order[]={2,3,4,5,6,7,8,9};
 unsigned matches=0;
 for(unsigned off=0;off<12;++off){
  unsigned r=pc(bass+off);if(!(mask&(1u<<r)))continue;
  unsigned relative=((mask>>r)|(mask<<(12-r)))&4095;
  bool found=false;
  for(unsigned i=0;i<sizeof(order)&&!found;++i){
   unsigned chord=order[i];
   for(unsigned quality=1;quality<=(chord==3?QUALITY_HDIM:6);++quality){
    if(chord_mask(chord,quality)!=relative)continue;
    out[matches].root=(unsigned char)r;out[matches].chord=(unsigned char)chord;out[matches].quality=(unsigned char)quality;
    ++matches;found=true;break;
   }
  }
 }
 return matches;
}
static void sort_offsets(int* a,unsigned n){for(unsigned i=1;i<n;++i){int v=a[i];unsigned j=i;while(j&&a[j-1]>v){a[j]=a[j-1];--j;}a[j]=v;}}
static void invert_offsets(int* a,unsigned n,unsigned inv){for(unsigned k=0;k<inv;++k){int v=a[0]+12;while(v<=a[n-1])v+=12;for(unsigned i=1;i<n;++i)a[i-1]=a[i];a[n-1]=v;}}
static unsigned raw_voice(unsigned chord,unsigned quality,unsigned voice,int* a){
 unsigned n=base_intervals(chord,quality,a);
 if(voice==0)return n;
 if(voice<=3){if(voice>=n)return 0;invert_offsets(a,n,voice);}
 else if(voice>=4&&voice<=6){unsigned inv=voice-4;if(n<3||inv>=n)return 0;invert_offsets(a,n,inv);a[1]+=12;while(a[1]<=a[n-1])a[1]+=12;}
 else if(voice==7){a[0]-=12;}
 else if(voice>=8&&voice<=10){unsigned inv=voice-8;if(inv>=n)return 0;invert_offsets(a,n,inv);a[n++]=-12;}
 else if(voice==11){if(n<3)return 0;a[0]-=12;a[1]+=12;while(a[1]<=a[n-1])a[1]+=12;}
 else if(voice==12){a[n++]=12;}
 else if(voice==13||voice==14){if(n<4)return 0;a[n-(voice==13?2:3)]-=12;}
 else return 0;
 sort_offsets(a,n);
 // Remove exact duplicates, not octave doublings.
 unsigned k=0;for(unsigned i=0;i<n;++i)if(!k||a[i]!=a[k-1])a[k++]=a[i];return k;
}
static bool voice_available(unsigned chord,unsigned quality,unsigned voice){
 if(!chord||voice>=VOICE_COUNT)return false;
 int a[MAX_TONES],b[MAX_TONES];unsigned n=raw_voice(chord,quality,voice,a);if(!n)return false;
 for(unsigned v=0;v<voice;++v){unsigned m=raw_voice(chord,quality,v,b);if(m!=n)continue;unsigned i=0;while(i<n&&a[i]==b[i])++i;if(i==n)return false;}
 return true;
}
static unsigned normalize_voice(unsigned chord,unsigned quality,unsigned voice){return voice_available(chord,quality,voice)?voice:0;}
static unsigned step_voice(unsigned chord,unsigned quality,unsigned voice,int delta){
 voice=normalize_voice(chord,quality,voice);
 while(delta>0){unsigned v=voice+1;while(v<VOICE_COUNT&&!voice_available(chord,quality,v))++v;if(v==VOICE_COUNT)break;voice=v;--delta;}
 while(delta<0){if(!voice)break;unsigned v=voice-1;while(v&&!voice_available(chord,quality,v))--v;voice=v;++delta;}
 return voice;
}
static unsigned voiced_tones(unsigned chord,unsigned quality,unsigned voice,int root,unsigned char* out){
 for(unsigned i=0;i<MAX_TONES;++i)((volatile unsigned char*)out)[i]=0;
 int a[MAX_TONES];unsigned n=raw_voice(chord,quality,voice,a),k=0;
 for(unsigned i=0;i<n;++i){int pitch=root+a[i];if(pitch>=0&&pitch<=127)out[k++]=(unsigned char)(pitch+1);}
 return k;
}
