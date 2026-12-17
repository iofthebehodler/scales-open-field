#include <cassert>
#include <cstdio>
#include <vector>
#include <initializer_list>
#include "examples/scales/scales.cpp"
extern "C" const Op1fCard op1f_card_scales={};
static bool sounding[128];static std::vector<int> events;static unsigned velocity[128];
int op1f_note_on(const Op1fCard*,unsigned n,unsigned v,unsigned){assert(n<128&&v&&v<128&&!sounding[n]);sounding[n]=true;velocity[n]=v;events.push_back(n+1);return 1;}
void op1f_note_off(const Op1fCard*,unsigned n,unsigned){assert(n<128&&sounding[n]);sounding[n]=false;events.push_back(-int(n+1));}
void key(int k,unsigned n,bool down,unsigned vel=100,unsigned from=0){Op1fKey e={32,down?1u:3u,0,k,n,down?vel:0u,0,from};assert(scales_key(&e));}
void turn(unsigned k,int delta,unsigned shift=0){Op1fInput e={36,4,k,delta*1024,0,0,shift,1};assert(scales_input(&e));}
void notes(std::initializer_list<int> expected){bool a[128]={};for(int n:expected)a[n]=true;for(unsigned i=0;i<128;++i)assert(a[i]==sounding[i]);}
int main(){assert(settings==0x10100);settings=0x10000;scales_run(0,1);key(7,60,true);key(8,61,true);notes({60});key(7,60,false);key(8,61,false);notes({});
 Op1fInput e={36,1,54,0,0,0,0,1};for(unsigned k=54;k<=57;++k){e.key=k;assert(!scales_input(&e));}
 turn(0,1);assert((settings&15)==1);turn(0,-1);assert((settings&15)==0);turn(2,1);assert(effective_fit(settings)==1);turn(1,1);assert(((settings>>4)&15)==1);turn(3,2);assert(((settings>>12)&15)==2);turn(0,1);assert(voice_id(settings)==1);turn(3,-2);assert(((settings>>12)&15)==0&&effective_fit(settings)==1);turn(3,2);assert(voice_id(settings)==1);turn(1,-10);assert(((settings>>16)&15)==1);turn(1,10);assert(((settings>>16)&15)==6);
 // Every chromatic pitch is a root; KEY, SCALE and FIT do not constrain chords.
 for(unsigned r=0;r<12;++r)for(unsigned s=0;s<12;++s)for(unsigned f=0;f<2;++f)for(unsigned n=53;n<77;++n){settings=r|(s<<4)|(f<<8)|0x12000;key(n-53,n,true);notes({int(n),int(n+4),int(n+7)});key(n-53,n,false);notes({});}
 settings=0x12100;events.clear();key(7,60,true,91);notes({60,64,67});key(11,64,true);assert(events.size()==3);turn(0,1);notes({64,67,72});assert(velocity[72]==91&&events.size()==9);turn(0,1);notes({67,72,76});assert(events.size()==15);key(11,64,false);assert(events.size()==15);turn(0,1);notes({60,67,76});turn(1,1);notes({60,67,75});turn(2,1); // change triad to seventh, OPEN retained
 notes({60,67,70,75});key(7,60,false);notes({});
 // Supplementary keys in inverted voicing remain silent even after chord release.
 settings=0x1012100;events.clear();key(7,60,true);notes({64,67,72});key(19,72,true);assert(events.size()==3);key(7,60,false);notes({});assert(events.size()==6);key(19,72,false);assert(events.size()==6);
 // BASS duplicates, including full 13th; root stays unchanged across successive edits.
 settings=0x8019100;key(7,60,true);notes({48,60,64,67,70,74,77,81});turn(0,1);notes({48,64,67,70,74,77,81,84});turn(0,-1);notes({48,60,64,67,70,74,77,81});key(7,60,false);notes({});
 // Overlapping chord owners preserve shared notes; unrelated held SCALE note remains.
 settings=0x12100;key(7,60,true);key(16,69,true);notes({60,64,67,69,73,76});turn(0,1);notes({64,67,72,73,76,81});key(7,60,false);notes({73,76,81});key(16,69,false);notes({});
 settings=0x10000;key(11,64,true);settings=0x12100;key(7,60,true);turn(0,1);notes({64,67,72});key(7,60,false);notes({64});key(11,64,false);notes({});
 // An entirely clipped inversion can recover on live edit; releasing does not stick.
 settings=0x1012100;key(7,127,true,77,1);notes({});turn(0,-1);notes({127});assert(velocity[127]==77);key(7,127,false,0,1);notes({});
 settings=0x12100;events.clear();turn(0,1);turn(2,1);turn(1,1);assert(events.empty());
 // Invalid voicing after changing chord type falls back to ROOT.
 settings=0x2012100;turn(2,-1);assert(((settings>>12)&15)==1&&voice_id(settings)==0);
 // HDIM is between DIM and AUG only for 7TH; regenerate exactly, preserving velocity.
 settings=0x33100;key(7,60,true,88);notes({60,63,66,69});
 turn(1,1);assert(((settings>>16)&15)==QUALITY_HDIM);notes({60,63,66,70});assert(velocity[70]==88);
 turn(1,1);assert(((settings>>16)&15)==4);notes({60,64,68,70});
 turn(1,-1);notes({60,63,66,70});turn(0,1);notes({63,66,70,72});
 turn(0,-1);notes({60,63,66,70});turn(2,-1);assert(((settings>>16)&15)==3);notes({60,63,66});key(7,60,false);notes({});
 turn(1,1);assert(((settings>>16)&15)==4);turn(1,-1);assert(((settings>>16)&15)==3);
 turn(2,1);turn(1,1);assert(((settings>>16)&15)==QUALITY_HDIM);
 turn(3,-2);assert(((settings>>12)&15)==0&&((settings>>16)&15)==QUALITY_HDIM);turn(3,2);assert(((settings>>12)&15)==3&&((settings>>16)&15)==QUALITY_HDIM);
 key(7,60,true);notes({60,63,66,70});key(7,60,false);notes({});
 turn(2,1);assert(((settings>>16)&15)==3&&((settings>>12)&15)==4);
 puts("HDIM contextual menu, live edits, mode round trip and release passed");
 // Last actual chord trigger supplies the TONES root; silent fingers do not.
 settings=0x22100; key(9,62,true);notes({62,65,69});assert(tones_root(settings)==2);
 key(12,65,true);assert(tones_root(settings)==2);key(12,65,false);
 turn(0,1);assert(voice_id(settings)==1);notes({65,69,74});
 turn(3,-1);assert(play_mode(settings)==TONES_MODE&&voice_id(settings)==1&&tones_root(settings)==2);
 // The chord can stay held while playing TONES notes. Shared notes release safely.
 key(7,60,true);notes({62,65,69,74});key(7,60,false);notes({65,69,74});
 key(9,62,false);notes({});
 key(7,60,true);notes({62});key(9,62,true);notes({62,65});key(10,63,true);notes({62,65});key(10,63,false);
 // Parameter edits do not regenerate already held single notes, just like SCALE.
 turn(0,1);assert(tones_root(settings)==3);notes({62,65});
 key(7,60,false);key(9,62,false);notes({});
 key(7,60,true);notes({63});key(7,60,false);notes({});
 turn(2,1);assert(((settings>>12)&15)==3);turn(1,1);assert(((settings>>16)&15)==3);
 turn(1,1);assert(((settings>>16)&15)==QUALITY_HDIM);
 key(7,60,true);key(9,62,true);key(11,64,true);key(12,65,true);notes({63,66,69,73});
 key(7,60,false);key(9,62,false);key(11,64,false);key(12,65,false);notes({});
 turn(3,1);assert(play_mode(settings)==CHORD_MODE&&voice_id(settings)==1&&((settings>>16)&15)==QUALITY_HDIM);
 key(7,60,true);notes({63,66,70,72});assert(tones_root(settings)==0);
 turn(3,-1);assert(play_mode(settings)==TONES_MODE);key(7,60,false);notes({});
 turn(3,-1);assert(play_mode(settings)==SCALE_MODE&&effective_fit(settings)==1);
 turn(3,1);assert(play_mode(settings)==TONES_MODE&&((settings>>12)&15)==3&&((settings>>16)&15)==QUALITY_HDIM);
 turn(3,99);assert(play_mode(settings)==FIND_MODE);turn(3,-99);assert(play_mode(settings)==SCALE_MODE);
 puts("TONES shared settings, root tracking, remapping, silent fingers, held-mode transitions passed");
 // Red encoder order and FIND pass-through: no generated notes, no shared-setting edits.
 settings=0x10100;turn(3,1);assert(play_mode(settings)==TONES_MODE);
 turn(3,1);assert(play_mode(settings)==CHORD_MODE);turn(3,1);assert(play_mode(settings)==FIND_MODE);
 unsigned before=settings;turn(2,5);turn(1,5);assert(settings==before);
 Op1fFrame f={40,&op1f_card_scales,0};
 key(7,60,true);key(11,64,true);key(14,67,true);key(16,69,true);notes({60,64,67,69});
 scales_frame(&f);assert(find_count==2&&find_matches[0].root==0&&find_matches[0].chord==4);
 unsigned event_count=events.size();turn(0,1);scales_frame(&f);
 assert(find_selected==1&&find_matches[1].root==9&&find_matches[1].chord==3&&events.size()==event_count&&settings==before);
 // Octave doubling does not create another interpretation; duplicate MIDI root ownership releases safely.
 key(19,72,true);scales_frame(&f);assert(find_count==2&&find_selected==1);
 key(19,72,false);key(60,60,true,100,1);scales_frame(&f);assert(find_count==2&&find_selected==1);
 key(7,60,false);notes({60,64,67,69});key(60,60,false,0,1);scales_frame(&f);assert(!find_count);
 // Held notes through FIND -> CHORD release at the original pitches.
 turn(3,-1);assert(play_mode(settings)==CHORD_MODE);key(11,64,false);key(14,67,false);key(16,69,false);notes({});
 key(7,60,true);notes({60,64,67});turn(3,1);scales_frame(&f);assert(!find_count);key(7,60,false);notes({});
 // Single notes, dyads, black keys and non-matches pass through.
 key(8,61,true);key(9,62,true);key(10,63,true);notes({61,62,63});scales_frame(&f);assert(!find_count);
 key(8,61,false);key(9,62,false);key(10,63,false);notes({});
 scales_frame(&f);assert(!find_count);turn(3,-1);assert(play_mode(settings)==CHORD_MODE);turn(3,-1);assert(play_mode(settings)==TONES_MODE);turn(3,-1);assert(play_mode(settings)==SCALE_MODE);
 puts("FIND mode navigation, chromatic input, ambiguous matches, note ownership and release passed");
 puts("Mode controls, chromatic chords, live VOICE/CHORD/MODE, original root/velocity, silent fingers, shared ownership, MIDI limits passed");}
