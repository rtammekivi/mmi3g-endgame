#include "sse.h"
typedef struct {
    int f0, f4, f8, f12, f16, f20, f24, f28, f32, f36, f40, f44, f48, f52, f56, f60, f64, f68, f72, f76, f80, f84, f88, f92;
} Cfg;

typedef struct {
    char p0[40];
    float f40, f44;
    int f48, f52, f56;
    float f60;
} Band;

typedef struct {
    float *f0, *f4, *f8, *f12, *f16;
    int f20;
    Band *f24;
    int f28, f32;
    int f36, f40, f44;
    float f48;
    int f52;
    float f56, f60, f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104, f108, f112, f116, f120, f124, f128, f132, f136, f140, f144, f148, f152;
    int f156;
} Obj;

typedef struct {
    float *f0, *f4, *f8;
    int *f12;
} Out;

extern int clear_pair(Obj *o);
int band_tracker_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    int ret;
    Obj *o = 0;
    Out *p = 0;
    int i;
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
        ret = mem_bytes(m, 16, (void **)pb);
        p = *pb;
        if (ret == 0) {
            ret = mem_bytes(m, 160, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        o->f28 = c->f0;
        o->f48 = c->f4 * 0.001f;
        o->f20 = (float)c->f0 * (float)c->f8 / (c->f12 * 1000.0f) + 0.5f;
        o->f32 = (c->f0 + o->f20 / 2) / o->f20;
        o->f44 = 120000.0f / c->f8 + 0.5f;
        r = o->f48 * 0.11729f;
        o->f64 = c->f20 * 0.000244140596f * r;
        o->f64 = o->f64 < 1.0f ? o->f64 : 1.0f;
        o->f40 = c->f16 / o->f48 + 0.5f;
        o->f68 = c->f28;
        o->f72 = c->f32;
        o->f76 = c->f36 * r * 0.000244140596f;
        o->f112 = c->f48 * 0.00390625f;
        o->f112 = o->f112 < 0.99999f ? o->f112 : 0.99999f;
        o->f108 = c->f44 * 0.00390625f;
        o->f108 = o->f108 > o->f112 ? o->f108 : o->f112;
        o->f116 = (float)c->f40 > 1.0f ? (float)c->f40 : 1.0f;
        o->f128 = 1.0f / o->f116;
        o->f120 = o->f108 - o->f112;
        o->f124 = o->f120 / (1.0f - o->f112) - 1.0f;
        o->f136 = c->f60 * 0.00390625f;
        o->f136 = o->f136 < 0.99999f ? o->f136 : 0.99999f;
        o->f132 = c->f56 * 0.00390625f;
        o->f132 = o->f132 > o->f136 ? o->f132 : o->f136;
        o->f140 = (float)c->f52 > 1.0f ? (float)c->f52 : 1.0f;
        o->f152 = 1.0f / o->f140;
        o->f144 = o->f132 - o->f136;
        o->f148 = o->f144 / (1.0f - o->f136) - 1.0f;
        o->f80 = c->f64 * r * 6.10351635e-05f;
        o->f84 = c->f68 * r * 0.000244140596f;
        o->f88 = c->f72 * 0.00390625f;
        o->f92 = c->f76 * 3.05175818e-05f;
        o->f96 = c->f80;
        o->f100 = c->f84;
        o->f104 = c->f88;
        o->f56 = c->f24 * o->f48 * 0.001f;
        o->f60 = c->f92 * o->f48 * 0.001f;
        if (ret == 0) {
            ret = mem_alloc(m, c->f0, 4, (void **)&o->f0);
            if (ret == 0) {
                ret = mem_alloc(m, c->f0, 4, (void **)&o->f8);
                if (ret == 0) {
                    ret = mem_alloc(m, c->f0, 4, (void **)&o->f4);
                    if (ret == 0) {
                        ret = mem_alloc(m, c->f0, 4, (void **)&o->f16);
                        if (ret == 0) {
                            ret = mem_alloc(m, c->f0, 4, (void **)&o->f12);
                            if (ret == 0) {
                                ret = mem_alloc(m, o->f20, 64, (void **)&o->f24);
                                if (ret == 0) {
                                    Band *const t = o->f24;
                                    Band *b;

                                    for (i = 0; i < o->f20; i++) {
                                        b = &t[i];
                                        b->f44 = (float)o->f32 * (float)c->f8 * 0.001f;
                                        b->f40 = b->f44 * (i + 0.5f);
                                        b->f48 = i * o->f32;
                                        b->f52 = o->f28 <= b->f48 + o->f32 ? o->f28 : b->f48 + o->f32;
                                        if (i == 0)
                                            b->f48 = o->f44;
                                        if (i == o->f20 - 1)
                                            b->f52 = o->f28 - 2;
                                        b->f56 = b->f52 - b->f48;
                                        b->f60 = 1.0f / b->f56;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (ret == 0) {
                p->f12 = &o->f20;
                p->f8 = o->f8;
                p->f4 = o->f4;
                ret = mem_alloc(m, c->f0, 4, (void **)&p->f0);
                if (ret == 0)
                    ret = clear_pair(o);
            }
        }
    }
    return ret;
}
