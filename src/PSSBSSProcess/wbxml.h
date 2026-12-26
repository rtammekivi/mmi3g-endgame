#ifndef WBXML_H
#define WBXML_H

#include "dlist.h"

struct wbxml_frame {
    void (*fn)(void *arg);
    void *arg;
    unsigned char level;
};

struct wbxml_chunk {
    struct wbxml_chunk *next;
};

struct wbxml_arena {
    char pad[8];
    struct wbxml_chunk *head;
    char *cur;
    unsigned short left;
    char pad12[2];
    unsigned char kind;
    unsigned char flags;
};

struct wbxml_in {
    char *data;
    unsigned short len;
    unsigned char type;
};

struct wbxml_tag {
    unsigned char page;
    unsigned char tag;
    char pad02[2];
    const char *name;
};

struct wbxml_sub {
    unsigned char type;
    unsigned char tag;
    unsigned short left;
    char *in;
    unsigned char flags;
    unsigned char page;
    unsigned char sp;
    struct {
        unsigned char tag;
        unsigned char page;
    } stack[12];
    char pad23;
    struct wbxml_in str;
    unsigned int val;
    unsigned char attr;
    unsigned char term;
    char pad32[2];
    unsigned char done;
    unsigned char curpage;
    unsigned short count;
    void *ctx;
    struct dl list;
    unsigned short bufLen;
    char pad46[2];
    void *buf;
    void (*fn)(unsigned char ev);
    struct wbxml_tag *tags;
};

struct wbxml_ev {
    unsigned char type;
    union {
        void *item;
    } u;
};

struct wbxml {
    unsigned char flags;
    unsigned char type;
    void (*cb)(struct wbxml_ev *ev);
    void *buf;
    struct wbxml_in *in;
    unsigned char pos;
    unsigned char stack[12];
    char pad1d[3];
    unsigned char state;
    unsigned char level;
    char pad22[2];
    struct wbxml_arena *arena;
    void *saved;
    struct dl list;
    unsigned char sp;
    char pad35[3];
    struct wbxml_frame frames[12];
    char pad0c8[24];
    struct wbxml_sub sub;
    struct wbxml_ev ev;
};

struct wbxml_item {
    struct dl link;
    unsigned short len;
    unsigned short done;
    unsigned short size;
    char pad0e[2];
    char *data;
};

struct wbxml_type {
    void *a;
    void *(*grammar)(void);
    int (*run)(unsigned char type);
    void *(*newArena)(void);
    unsigned char kind;
    char pad11[3];
    void *b;
};

extern struct wbxml_type *wbxml_types[] __asm__("d_083a0848");

struct wbxml_glob {
    char pad000[0x8a0];
    struct wbxml *cur;
    struct wbxml_sub *sub;
};

extern struct wbxml_glob wbxml_g __asm__("d_083d4550");

struct wbxml *wbxml_SetCurrent(struct wbxml *t) __asm__("FUN_080c6fc8");
void wbxml_Init(struct wbxml *t, unsigned char type, void (*cb)(struct wbxml_ev *)) __asm__("FUN_080c6fe8");
void *wbxml_Run(struct wbxml *t, int *empty) __asm__("FUN_080c7060");
void wbxml_SetAbort(unsigned char *p) __asm__("FUN_080c714c");
void wbxml_FreePkt(struct wbxml *t, struct wbxml_arena *m) __asm__("FUN_080c716c");
void wbxml_Close(struct wbxml *t) __asm__("FUN_080c7218");
void wbxml_Queue(struct wbxml *t, struct dl *n) __asm__("FUN_080c7348");
int wbxml_Decode(struct wbxml *t, void *buf) __asm__("FUN_080c7360");
unsigned short wbxml_Count(struct wbxml *t, void *buf) __asm__("FUN_080c73cc");
void wbxml_QueueOut(struct wbxml *t, struct wbxml_item *it) __asm__("FUN_080c742c");
int wbxml_ArenaGrow(struct wbxml_arena *a, unsigned short size) __asm__("FUN_080c7478");
void *wbxml_ArenaAlloc(struct wbxml_arena *a, int size) __asm__("FUN_080c74d4");
void *wbxml_ArenaAllocLink(struct wbxml_arena *a, unsigned short size, void **list) __asm__("FUN_080c7524");
struct wbxml_arena *wbxml_PktAlloc(unsigned short hdr, unsigned short size) __asm__("FUN_080c7564");
unsigned char wbxml_PopByte(void) __asm__("FUN_080c75c0");
void wbxml_PushByte(unsigned char c) __asm__("FUN_080c75f4");
int wbxml_DecodeOpaque(unsigned char kind) __asm__("FUN_080c7624");
int wbxml_DecodeAttr(unsigned char kind, unsigned char k2) __asm__("FUN_080c76d8");
int wbxml_DecodeTable(void *g, unsigned char kind) __asm__("FUN_080c7770");
int wbxml_DecodeList(void *g, unsigned char kind) __asm__("FUN_080c7988");
int wbxml_Feed(struct wbxml_arena *m) __asm__("FUN_080c7a18");
void wbxml_Pop(void) __asm__("FUN_080c7b14");
void *wbxml_Alloc(int size) __asm__("FUN_080c7b54");
void *wbxml_AllocLink(int size, void *x) __asm__("FUN_080c7b9c");
void wbxml_Concat(struct wbxml_in *p) __asm__("FUN_080c7be8");
void wbxml_ConcatAt4(char *p) __asm__("FUN_080c7d40");
void *wbxml_NewPkt(int size) __asm__("FUN_080c7d58");
void wbxml_Push(void (*fn)(void *), void *arg) __asm__("FUN_080c7d98");
void wbxml_Repeat(void *arg) __asm__("FUN_080c7de8");
void wbxml_Step(void) __asm__("FUN_080c7e1c");
void wbxml_Token(unsigned char c) __asm__("FUN_080c7ec4");
void wbxml_Suspend(void) __asm__("FUN_080c7f44") __attribute__((nothrow));

struct el108;
struct el28;
struct el36;
struct el52;
struct el56;
struct el60;
struct el76;
struct el88;
struct wbxml_anchor;
struct wbxml_data;
struct wbxml_loc;
struct wbxml_mem;
struct wbxml_meta;
struct wbxml_meta2;
struct wbxml_sitem;

struct wbxml_arena *wbxml_NewElement(void) __asm__("FUN_080c7f68");
void wbxml_El25(struct el60 *p) __asm__("FUN_080c8050");
void wbxml_El22(struct el52 *p) __asm__("FUN_080c8124");
void wbxml_El28(struct el56 *p) __asm__("FUN_080c8228");
void wbxml_El7(struct el88 *p) __asm__("FUN_080c8334");
void wbxml_El21(struct el76 *p) __asm__("FUN_080c8440");
void wbxml_El15(struct el28 *p) __asm__("FUN_080c8588");
void wbxml_El17(struct el28 *p) __asm__("FUN_080c8674");
void wbxml_El16(struct el108 *p) __asm__("FUN_080c870c");
void wbxml_ElDefault(struct el36 *p) __asm__("FUN_080c8800");
void wbxml_ElMeta(struct wbxml_meta *p) __asm__("FUN_080c888c");
void wbxml_ElAnchor(struct wbxml_anchor *p) __asm__("FUN_080c895c");
void wbxml_ElMem(struct wbxml_mem *p) __asm__("FUN_080c8990");
void wbxml_ElData(struct wbxml_data *p) __asm__("FUN_080c89e0");
void wbxml_ElItem(struct wbxml_sitem *p) __asm__("FUN_080c8aac");
void wbxml_ElMetInf(struct wbxml_meta2 *p) __asm__("FUN_080c8b5c");
void wbxml_ElCred(void *p) __asm__("FUN_080c8ba8");
void wbxml_ElTarget(struct wbxml_loc *p) __asm__("FUN_080c8bdc");
void wbxml_ElSource(struct wbxml_loc *p) __asm__("FUN_080c8c14");

void *internStarRec_PAL_malloc(int size);
void internStarRec_PAL_free(void *p);
void FUN_081d5c7c(void *p, int c, int n);
void FUN_081d5c38(void *d, const void *s, int n);
void wbxml_OutInit(struct wbxml_tag *tags, void *ctx, void (*fn)(unsigned char)) __asm__("FUN_080da264");
void wbxml_OutFreeBuf(void) __asm__("FUN_080da2a0");
void wbxml_OutAbort(void) __asm__("FUN_080da2d8");
unsigned char wbxml_OutFindTag(void) __asm__("FUN_080da4a0");
int wbxml_OutWrite(char *src, unsigned short n, int all) __asm__("FUN_080da504");
int wbxml_OutOpaque(unsigned char kind, unsigned short len) __asm__("FUN_080da5dc");
int wbxml_OutTag(unsigned char idx, unsigned char how) __asm__("FUN_080da674");
void *wbxml_OutTakeItem(void) __asm__("FUN_080da758");
int FUN_080da84c(char *p, unsigned short n);

#endif
