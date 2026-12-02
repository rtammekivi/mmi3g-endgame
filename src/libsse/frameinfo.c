#include "sse.h"

typedef struct {
    char pad[96];
} SseFrame;

typedef struct {
    char pad0[0x1e];
    unsigned short count;
    char pad1[0x110 - 0x20];
    SseFrame *frames;
    char pad2[0x214 - 0x114];
    int cur;
} SseHistory;

typedef struct {
    char pad0[40];
    int f28;
    int f2c;
    char pad1[60 - 48];
    short f3c;
    short f3e;
    char pad2[70 - 64];
    short f46;
    char pad3[74 - 72];
    short f4a;
    float f4c;
    char pad4[83 - 80];
    char f53;
    char pad5;
    signed char f55;
    char pad6[88 - 86];
    char f58;
} SseInfoSrc;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    short f10;
    short f12;
    short f14;
    short pad;
    int f18;
    short f1c;
} SseInfo;

SseFrame *history_frame(SseHistory *s, int k)
{
    SseFrame *base = s->frames;
    SseFrame *ret;
    int cur, n, j;

    if (base == 0)
        return 0;
    cur = s->cur;
    if (cur == -1)
        return base;
    n = s->count;
    ret = base + cur;
    if ((k > 0) & (k <= n)) {
        j = cur - k;
        if (j < 0)
            j = j + n + 1;
        ret = base + j;
    }
    return ret;
}

void fill_info(unsigned short n, SseInfoSrc *c, SseInfo *o)
{
    int x;
    short *p;

    o->f0 = c->f28;
    o->f18 = c->f3e;
    o->f10 = c->f46;
    o->fc = c->f2c;
    x = 0;
    if (c->f53 != 0 && c->f58 == 0)
        x = 1;
    o->f8 = x;
    o->f4 = c->f55;
    p = &o->f12;
    *p++ = c->f4a;
    if (c->f4c < 0.0f)
        *p = c->f4c - 0.5f;
    else
        *p = c->f4c + 0.5f;
    if (n > 1)
        o->f1c = c->f3c;
}

int check_pointers(void **p, unsigned short n)
{
    int ret = 0x101;
    int i;

    if (p != 0) {
        for (i = 0; i < n; i++)
            if (p[i] == 0)
                i = n;
        if (i == n)
            ret = 0;
    }
    return ret;
}
