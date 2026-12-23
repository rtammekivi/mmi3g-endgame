#include "sse.h"
typedef struct {
    short h0, h2, h4, h6;
    float f8;
    int f12, f16, f24_, f24;
    int f28;
    float *f32;
    int f36, f40, f44, f48, f52, f56;
    short h60, h62, h64;
    unsigned short h66;
    short h68, h70, h72, h74, h76, h78, h80;
    int f84, f88, f92;
} Cfg;

typedef struct {
    void *f0;
    void *f4;
    int f8, f12;
    char p16[12];
    float f28, f32;
    float f36;
    char p40[8];
    int f48, f52;
    float f56;
    char p60[28];
    int f88;
    unsigned f92, f96, f100;
    int f104;
    short h108;
} Filter;

typedef struct {
    unsigned f0;
    float f4, f8, f12;
    float *f16;
    void *f20;
    void *f24;
    Filter *f28;
    void *f32;
} Obj;

typedef struct {
    void *f0;
} Out;

extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern float level_exp(float x);
extern int ramp_new(SseMem *m, int a, int b, int c, int n, void **out);
extern int loudness_new(SseMem *m, int n, int a, int b, int c, int d, int e, int f, int g, int h, int i, void **out);
extern int vec_new(SseMem *m, int n, void **out);
extern int reset_filter(Obj *o);
int filter_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    int ret;
    Obj *o = 0;
    Out *p;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else {
        *pa = 0;
        *pb = 0;
        ret = mem_bytes(m, 4, (void **)pb);
        p = *pb;
        if (ret == 0)
            ret = mem_alloc(m, (unsigned short)c->h0, 2, &p->f0);
        if (ret == 0) {
            ret = mem_bytes(m, 48, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        o->f0 = (unsigned short)c->h0;
        o->f4 = c->f28 * 0.01f;
        o->f8 = c->f28 * 0.01f;
        o->f12 = c->h60;
        ret = mem_scratch(m, o->f0, 4, &o->f24);
    }
    if (ret == 0 && c->f12 != 0) {
        ret = mem_bytes(m, 112, (void **)&o->f28);
        if (ret == 0) {
            if (c->h68 != 0)
                o->f28->h108 = 1;
            else
                o->f28->h108 = 0;
            o->f28->f104 = c->f8;
            o->f28->f92 = (unsigned short)c->h0;
            o->f28->f96 = (unsigned short)c->h2;
            o->f28->f100 = (unsigned short)c->h4;
            o->f28->f88 = c->f36;
            o->f28->f32 = level_exp(c->h62 * 100.0f);
            o->f28->f28 = o->f12 / o->f28->f32;
            o->f28->f36 = level_exp(c->h66 * -100.0f);
            o->f28->f56 = level_exp(c->h64 * 100.0f);
            o->f28->f48 = c->f52;
            o->f28->f52 = c->f56;
            o->f28->f8 = c->f40 * (float)(unsigned short)c->h6 * 0.001f;
            o->f28->f12 = (unsigned short)c->h0 + o->f28->f8 - 1;
            ret = mem_alloc(m, o->f28->f12, 4, &o->f28->f0);
        }
        if (ret == 0)
            ret = ramp_new(m, c->f40, c->f44, c->f48, (unsigned short)c->h6, &o->f28->f4);
        if (ret == 0)
            ret = mem_alloc(m, 1, 4, (void **)((char *)o->f28 + 76));
        if (ret == 0)
            ret = mem_alloc(m, o->f28->f96, 4, (void **)((char *)o->f28 + 68));
        if (ret == 0)
            ret = mem_alloc(m, 1, 4, (void **)((char *)o->f28 + 72));
    }
    if (ret == 0 && c->f24 != 0)
        ret = loudness_new(m, (unsigned short)c->h0, c->h70, c->h72, c->h74, c->h76, c->h78, c->h80, c->f84, c->f88, c->f92, &o->f32);
    if (ret == 0 && c->f16 != 0) {
        if (c->f32 == 0)
            ret = 0x116;
        else {
            o->f16 = &c->f32[(int)c->f32[0]];
            ret = vec_new(m, (int)*o->f16, &o->f20);
        }
    }
    if (ret == 0)
        ret = reset_filter(o);
    return ret;
}
