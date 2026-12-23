#include "sse.h"
typedef struct {
    unsigned short f0, f2, f4, f6;
    int *f8;
    float f12, f16;
    int f20, f24;
    float *f28, *f32;
    int f36, f40, f44, f48, f52;
    void *f56;
} Cfg;

typedef struct {
    float f0;
    int f4, f8, f12, f16, f20;
    char p24[4];
    int *f28;
    void *f32;
    float *f36, *f40;
    void *f44, *f48;
    int f52, f56;
    void *f60;
    float *f64;
    int f68;
    void *f72, *f76;
    float f80, f84, f88, f92;
    char p96[8];
} Obj;

typedef struct {
    void *f0;
} Out;

extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern int vec_new(SseMem *m, int n, void **out);
extern int ramp_new(SseMem *m, int a, int b, int c, int n, void **out);
extern int gain_control_new(SseMem *m, void *c, void **pa, void **pb);
extern void fill_one(float *p, float v, int n);
extern int get_word(int *p, int *out);
extern int reset_ramps(Obj *o);
int ramps_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    Obj *o = 0;
    Out *p;
    int size = 0, limit;
    int ret = 0;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else {
        *pb = 0;
        *pa = 0;
        if (c->f2 == 0)
            ret = 0x111;
        else if (c->f0 > (3 * c->f4) >> 2)
            ret = 0x112;
        else if (c->f28 == 0)
            ret = 0x116;
        else if ((int)c->f28[2] != c->f4)
            ret = 0x114;
        else if ((int)c->f28[3] < c->f0)
            ret = 0x112;
        else if (c->f40 < 1 || c->f40 > 0x7fff)
            ret = 0x501;
        else {
            size = (int)c->f28[1];
            if (size != c->f4 && size != 2 * c->f4 && size != 3 * c->f4)
                ret = 0x115;
        }
        if (ret == 0) {
            ret = mem_bytes(m, 4, (void **)pb);
            p = *pb;
        }
        if (ret == 0)
            ret = mem_alloc(m, c->f0, 2, &p->f0);
        if (ret == 0) {
            ret = mem_bytes(m, 104, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        const int mode = c->f20;

        o->f8 = c->f4;
        o->f4 = c->f0;
        o->f12 = c->f6;
        if (mode == 2) {
            o->f56 = c->f36 * c->f2 / 1000;
            o->f20 = size + o->f56 - 1;
        } else {
            o->f56 = 0;
            o->f20 = size;
        }
        ret = mem_alloc(m, o->f20, 4, &o->f44);
    }
    if (ret == 0 && c->f32 != 0) {
        o->f40 = &c->f32[(int)c->f32[0]];
        ret = vec_new(m, (int)*o->f40, &o->f32);
    }
    if (ret == 0 && c->f20 == 2)
        ret = ramp_new(m, c->f36, c->f44, c->f48, c->f2, &o->f60);
    if (ret == 0 && c->f56 != 0)
        ret = gain_control_new(m, c->f56, &o->f72, &o->f76);
    if (ret == 0) {
        o->f88 = c->f16;
        o->f28 = c->f8;
        o->f80 = c->f52 * 0.01f;
        o->f84 = c->f52 * 0.01f;
        o->f16 = size;
        const int first = (int)c->f28[0];
        const int rate = c->f40;
        o->f36 = &c->f28[first];
        o->f52 = c->f20;
        o->f92 = rate;
        o->f0 = c->f12;
        o->f68 = c->f24;
        ret = mem_scratch(m, o->f12, 8, &o->f48);
    }
    if (ret == 0)
        ret = mem_alloc(m, o->f12, 8, (void **)&o->f64);
    if (ret == 0) {
        fill_one(o->f64, 1.0f, o->f12);
        if (get_word(o->f28, &limit) != 0 || limit < o->f8)
            ret = 0x114;
    }
    if (ret == 0)
        ret = reset_ramps(o);
    return ret;
}
