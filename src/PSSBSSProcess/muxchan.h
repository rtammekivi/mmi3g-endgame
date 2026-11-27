#ifndef MUXCHAN_H
#define MUXCHAN_H

struct MuxPool {
    void *free;
    int used;
};

struct MuxRing {
    unsigned char *buf;
    unsigned int size;
    unsigned int count;
    unsigned char *start;
    unsigned char *end;
    unsigned char *rd;
    unsigned char *wr;
    int f28;
    int empty;
};

struct MuxBuf {
    struct MuxBuf *next;
    struct MuxBuf *prev;
    unsigned char *data;
    unsigned int len;
    int f10;
};

struct MuxList {
    struct MuxBuf *next;
    struct MuxBuf *prev;
};

struct MuxChan;

struct MuxCtl {
    void *owner;
    struct MuxRing ring;
    int f28;
    int f2c;
    int f30;
    int f34;
    unsigned char hdr[32];
    unsigned char *hdrp;
    int hdrlen;
    char pad60[32];
};

struct Mux {
    int f00;
    struct MuxChan *chan[5];
    char pad018[0xdc];
    char ctl[1];
};

struct MuxChan {
    struct Mux *mux;
    struct MuxList txbufs;
    struct MuxList rxbufs;
    struct MuxRing tx;
    struct MuxRing rx;
    int maxcredits;
    int dlci;
    int f64;
    unsigned int hiwat;
    unsigned int lowat;
    unsigned char state;
    unsigned char msc;
    unsigned int flags;
    struct MuxBuf *txcur;
    unsigned int txleft;
    unsigned char *txptr;
    struct MuxBuf *rxcur;
    int credits;
    unsigned int maxlen;
};

void MuxPool_Free(void *p) __asm__("FUN_0815d318");
int MuxRing_Alloc(struct MuxRing *r, unsigned int size) __asm__("FUN_08164038");
void MuxRing_Free(struct MuxRing *r) __asm__("FUN_081640a4");
void MuxRing_Reset(struct MuxRing *r) __asm__("FUN_081640cc");
int MuxRing_Write(struct MuxRing *r, const unsigned char *src, unsigned int n) __asm__("FUN_081640ec");
int MuxRing_Read(struct MuxRing *r, unsigned char *dst, unsigned int n) __asm__("FUN_08164180");
unsigned char Mux_CalcFCS(unsigned char *p, int len) __asm__("FUN_0815d17c");
int Mux_SendMSC(void *ctl, int dlci, unsigned char v24, unsigned char brk) __asm__("FUN_0815dc14");

void MuxChan_CheckFlowCtrl(struct MuxChan *c) __asm__("FUN_0815d490");
void MuxChan_FreeBuf(struct MuxBuf *b) __asm__("FUN_0815d5a8");

void MuxChan_Init(struct MuxChan *c, unsigned int maxlen) __asm__("FUN_0815d338");
void MuxList_Flush(struct MuxList *l) __asm__("FUN_0815d7d8");
void MuxChan_Destroy(struct MuxChan **pc) __asm__("FUN_0815d82c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

void MuxParser_Reset(void *p) __asm__("FUN_0815ce28");

#endif
