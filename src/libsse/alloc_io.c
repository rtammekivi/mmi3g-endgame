#include "sse.h"

typedef struct {
    int magic;
    char pad[0x130];
    char msg[200];
    char pad4[0x218 - 0x1fc];
    SseMem *mem;
} IoHandle;

typedef struct {
    char pad[0xda];
    unsigned short size;
    char pad2[0xe6 - 0xdc];
    unsigned short n0;
    unsigned short n1;
} IoBody;

typedef struct {
    int n0;
    int n1;
    void **a0;
    void **a1;
    void *b;
} IoOut;

int mem_bytes(SseMem *m, int n, void **out);
int mem_array(SseMem *m, int n, int size, int count, void ***out);

int alloc_io(SSE *h, IoOut *o)
{
    int ret = 0;
    IoHandle *p = (IoHandle *)h;
    IoBody *b = (IoBody *)((char *)h + 4);

    o->n0 = 0;
    o->n1 = 0;
    o->a0 = 0;
    o->a1 = 0;
    if (b->n0 != 0) {
        o->n0 = b->n0;
        ret = mem_array(p->mem, b->n0, b->size, 2, &o->a0);
        if (ret != 0)
            StarRec_PAL_strncpy(p->msg, "error allocating memory for microphone output", 200);
    }
    if (ret == 0 && b->n1 != 0) {
        o->n1 = b->n1;
        ret = mem_array(p->mem, b->n1, b->size, 2, &o->a1);
        if (ret != 0)
            StarRec_PAL_strncpy(p->msg, "error allocating memory for receive output", 200);
    }
    if (ret == 0) {
        ret = mem_bytes(p->mem, 32, &o->b);
        if (ret != 0)
            StarRec_PAL_strncpy(p->msg, "error allocating memory for FrameInfo struct", 200);
    }
    return ret;
}
