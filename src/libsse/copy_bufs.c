#include "sse.h"

typedef struct {
    int a;
    int b;
} Pair;

typedef struct {
    char pad[30];
    short n;
    char pad32[0xe4 - 32];
    unsigned short cnt;
    unsigned short w;
} BufIn;

typedef struct {
    void *p0;
    void *p1;
    void *p2;
    void *p3;
    void *p4;
    void *p5;
    void *p6;
    int pad;
    Pair *q;
    char pad36[20];
    float f56;
} BufDst;

typedef struct {
    void *p0;
    void *p1;
    void *p2;
    void *p3;
    void *p4;
    void *p5;
    int pad[1];
    Pair *q;
    char pad32[16];
    float f48;
} BufSrc;

extern void copy_complex(void *dst, void *src, int n);

void copy_bufs(BufIn *a, BufDst *d, BufSrc *s, void *x)
{
    unsigned size;

    if (a->n != 0) {
        size = a->w;
        copy_complex(d->p0, x, a->cnt);
        size <<= 2;
        StarRec_PAL_memcpy(d->p1, s->p0, size);
        StarRec_PAL_memcpy(d->p2, s->p1, size);
        StarRec_PAL_memcpy(d->p3, s->p2, size);
        StarRec_PAL_memcpy(d->p4, s->p3, size);
        StarRec_PAL_memcpy(d->p5, s->p4, size);
        StarRec_PAL_memcpy(d->p6, s->p5, size);
        *d->q = *s->q;
    } else {
        d->p1 = s->p0;
        d->p0 = x;
        d->p2 = s->p1;
        d->p3 = s->p2;
        d->p4 = s->p3;
        d->p5 = s->p4;
        d->p6 = s->p5;
        d->q = s->q;
    }
    d->f56 = s->f48;
}
