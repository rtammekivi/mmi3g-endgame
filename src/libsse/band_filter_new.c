#include "sse.h"
typedef struct {
    short h0, h2, h4, h6;
    int f8, f12, f16, f20;
    short h24, h26, h28, h30, h32, h34, h36, h38;
    float f40, f44, f48, f52, f56, f60, f64, f68;
    int f72;
} Cfg;

typedef struct {
    short h0, h2, h4;
    float *f8;
} Band;

typedef struct {
    int f0, f4, f8, f12;
    short h16, h18, h20, h22, h24, h26, h28, h30, h32, h34;
    float f36, f40;
    Band *f44;
    void *f48;
    short h52, h54, h56, h58;
    void *f60;
    float f64, f68, f72;
    char p76[12];
    float f88, f92, f96;
    char p100[4];
} Obj;

typedef struct {
    void *f0, *f4, *f8, *f12;
    int f16;
    void *f20;
    void *f24;
} Out;

extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern void band_filter_init(short a, short b, short c, Band *t, short d, short e, float hi, float lo);
extern int clear_buf60(Obj *o);
int band_filter_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    int ret;
    Obj *o = 0;
    Out *p = 0;
    short lo, mid, hi;
    int i, n;
    float r;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else {
        *pb = 0;
        *pa = 0;
        ret = mem_bytes(m, 28, (void **)pb);
        p = *pb;
        if (ret == 0) {
            ret = mem_bytes(m, 104, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        lo = c->h24 * 1000 / c->f8;
        mid = c->h26 * 1000 / c->f8;
        mid = mid < c->f16 - 1 ? mid : c->f16 - 1;
        hi = c->h28 * 1000 / c->f8;
        hi = hi < c->f20 - 1 ? hi : c->f20 - 1;
        if (mid >= hi || lo >= mid)
            ret = 0x10f;
    }
    if (ret == 0) {
        o->f0 = c->f12;
        o->f8 = c->f16;
        o->f12 = c->f20;
        o->h16 = c->h24;
        o->h18 = c->h26;
        o->h20 = c->h28;
        o->h52 = lo;
        o->h54 = mid;
        o->h58 = hi;
        o->h56 = mid;
        if (o->f0 != 0) {
            o->h56 = 2 * mid - lo + 1;
            o->h56 = o->h56 < o->f8 - 1 ? o->h56 : o->f8 - 1;
        }
        o->h22 = c->h30;
        o->h24 = c->h32;
        o->h26 = 50;
        o->h28 = c->h34;
        o->h30 = c->h36;
        o->h32 = o->h28;
        o->h34 = o->h30;
        o->f36 = c->f40;
        o->f40 = c->f44;
        o->f64 = c->f56 * c->h4 * 0.001f;
        o->f68 = c->f52 * c->h4 * 0.001f + 1.0f;
        o->f72 = c->f48 * c->h4 * 0.001f + 1.0f;
        o->f92 = c->f64 * c->h4 * 0.001f;
        o->f96 = c->f68 * c->h4 * 0.001f;
        o->f88 = c->f60;
        n = mid - lo + 1;
        ret = mem_alloc(m, n, 12, (void **)&o->f44);
        for (i = 0; i < n; i++)
            if (ret == 0)
                ret = mem_alloc(m, hi - lo + 1, 4, (void **)&o->f44[i].f8);
        if (ret == 0)
            ret = mem_alloc(m, o->f12, 4, &o->f60);
        if (ret == 0)
            ret = mem_scratch(m, o->f12, 4, &o->f48);
        if (ret == 0) {
            band_filter_init(lo, mid, hi, o->f44, o->h22, o->h24, o->f36, o->f40);
            ret = mem_alloc(m, c->f20, 8, &p->f0);
        }
        if (ret == 0)
            ret = mem_alloc(m, c->f20, 4, &p->f4);
        if (ret == 0)
            ret = mem_alloc(m, c->f20, 4, &p->f8);
        if (ret == 0)
            ret = mem_alloc(m, c->f20, 4, &p->f12);
        if (ret == 0) {
            p->f16 = c->f72;
            ret = mem_alloc(m, c->f72, 64, &p->f20);
        }
        if (ret == 0)
            ret = clear_buf60(o);
    }
    return ret;
}
