#pragma once
#define OP1F_NAMED(x)
#define OP1F_COLOUR(r,g,b) ((unsigned(r)<<16)|(unsigned(g)<<8)|unsigned(b))
struct Op1fCard{};
struct Op1fInput {unsigned bytes,what,key;int turn;unsigned mode,screen,shift,mine;};
struct Op1fFrame{unsigned bytes; const Op1fCard* page; void* canvas;unsigned shift;unsigned ms,disk,popup;};
struct Op1fKey{unsigned bytes,what,host;int key;unsigned note,velocity,shift,from;};
struct Op1fTick{unsigned bytes,host,pulse,count,tempo,us,clock,jumped;};
enum {OP1F_DOWN=1,OP1F_UP=3,OP1F_TURN=4,OP1F_FROM_MIDI=1};
static unsigned op1f_mask(){return 0;}static void op1f_unmask(unsigned){}
static int op1f_page_stand_in(const Op1fCard*,unsigned,void*){return 1;}
#ifdef SCALES_RENDER_TEST
void op1f_paint_text(void*,int,int,const char*,unsigned,int);
void op1f_paint_box(void*,int,int,int,int,unsigned);
#else
static void op1f_paint_text(void*,int,int,const char*,unsigned,int){}
static void op1f_paint_box(void*,int,int,int,int,unsigned){}
#endif
int op1f_note_on(const Op1fCard*,unsigned,unsigned,unsigned);
void op1f_note_off(const Op1fCard*,unsigned,unsigned);

enum {OP1F_CENTRE=1};
#ifdef SCALES_RENDER_TEST
void* op1f_picture(const Op1fCard*,const char*);
void* op1f_node(void*,const char*);
void op1f_show(void*,int);
int op1f_text_set(void*,const char*,const char*,int,unsigned);
#else
static void* op1f_picture(const Op1fCard*,const char*){return 0;}
static void* op1f_node(void*,const char*){return 0;}
static void op1f_show(void*,int){}
static int op1f_text_set(void*,const char*,const char*,int,unsigned){return 1;}
#endif

enum {OP1F_NO_FILE=-1,OP1F_TOO_LARGE=-2,OP1F_NOT_NOW=-3,OP1F_NO_FOLDER=-4,OP1F_FAILED=-6};
#ifdef SCALES_PERSIST_TEST
int op1f_read(const Op1fCard*,unsigned,const char*,void*,unsigned);
int op1f_write(const Op1fCard*,unsigned,const char*,const void*,unsigned);
#else
static int op1f_read(const Op1fCard*,unsigned,const char*,void*,unsigned){return OP1F_NO_FILE;}
static int op1f_write(const Op1fCard*,unsigned,const char*,const void*,unsigned n){return n;}
#endif
