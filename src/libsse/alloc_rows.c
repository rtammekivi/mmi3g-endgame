#include "sse.h"

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    void *f14;
    void *f18;
    void *f1c;
    void *f20;
    char pad24[0x60 - 0x24];
} Row;

typedef struct {
    char pad0[0x1a];
    unsigned short f1a;
    char pad1c[0x48 - 0x1c];
    int f48;
    char pad4c[0xe0 - 0x4c];
    unsigned short fe0;
    unsigned short fe2;
    char pade4[0x10c - 0xe4];
} SseConfig;

typedef struct {
    int magic;
    SseConfig cfg;
    Row *rows;
    char pad114[0x218 - 0x114];
    SseMem *mem;
    char pad21c[0x224 - 0x21c];
    void ***f224;
    char pad228[0x238 - 0x228];
    void ***f238;
    int f23c;
    void ***f240;
    char pad244[0x290 - 0x244];
    void **f290;
} SseHandle;

void reset_rows(SseHandle *h) ;

int alloc_rows(SseHandle *h)
{
    const SseConfig *c = &h->cfg;
    const int n = c->f1a + 1;
    SseMem *mem = h->mem;
    int ret;
    Row *r;

    ret = mem_alloc(mem, n, sizeof(Row), (void **)&h->rows);
    if (ret == 0) {
        if (n > 1) {
            int i;
            const int len = c->fe2;
            const int width = c->fe0;

            for (i = 0; i < n && ret == 0; i++) {
                r = &h->rows[i];
                if (ret == 0)
                    ret = mem_alloc(mem, width, 8, &r->f0);
                if (ret == 0)
                    ret = mem_alloc(mem, len, 4, &r->f4);
                if (ret == 0)
                    ret = mem_alloc(mem, len, 4, &r->f8);
                if (ret == 0)
                    ret = mem_alloc(mem, len, 4, &r->fc);
                if (ret == 0)
                    ret = mem_alloc(mem, len, 4, &r->f10);
                if (ret == 0)
                    ret = mem_alloc(mem, len, 4, &r->f14);
                if (ret == 0)
                    ret = mem_alloc(mem, len, 4, &r->f18);
                if (ret == 0)
                    ret = mem_bytes(mem, 8, &r->f20);
                if (c->f48 != 1)
                    if (ret == 0)
                        ret = mem_alloc(mem, len, 4, &r->f1c);
            }
        } else {
            void **a;
            void **b;

            r = h->rows;
            r->f0 = **h->f224;
            a = *h->f238;
            r->f4 = a[1];
            r->f8 = a[2];
            r->fc = a[0];
            b = *h->f240;
            r->f10 = b[1];
            r->f14 = b[0];
            r->f18 = b[2];
            r->f20 = a[3];
            if (c->f48 != 1)
                r->f1c = h->f290[1];
        }
        if (ret == 0)
            reset_rows(h);
    }
    return ret;
}
