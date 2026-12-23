#include "sse.h"
typedef struct {
    short h0, h2, h4, h6, h8, h10, h12, h14, h16, h18, h20, h22, h24, h26, h28;
} Cfg;

typedef struct {
    float f0, f4, f8, f12;
    char p16[8];
    int f24;
    int f28;
    float f32, f36, f40, f44, f48, f52, f56;
    float f60, f64, f68, f72;
    char p76[8];
    float f84, f88;
    int f92;
} Obj;

typedef struct {
    float *f0;
} Out;

extern int mem_bytes(SseMem *m, int n, void **out);
extern float level_exp(float x);
extern int init_obj_b(Obj *o);
int gain_control_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    int ret;
    Obj *o = 0;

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
        if (ret == 0) {
            ret = mem_bytes(m, 96, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        (*pb)->f0 = &o->f60;
        o->f88 = c->h4;
        o->f84 = c->h2;
        o->f72 = c->h0;
        o->f52 = c->h8 * 0.01f;
        o->f48 = c->h6 * 0.01f;
        o->f56 = c->h10 * 0.01f;
        o->f64 = c->h14 * 0.01f;
        o->f68 = c->h12 * 0.01f;
        o->f0 = level_exp(c->h20) * 32767.0f;
        o->f0 = 100.0f > o->f0 ? 100.0f : o->f0 > 32767.0f ? 32767.0f : o->f0;
        o->f4 = level_exp(c->h20 - c->h22) * 32767.0f;
        o->f4 = 10.0f > o->f4 ? 10.0f : o->f4 > o->f0 - 1.0f ? o->f0 - 1.0f : o->f4;
        o->f8 = o->f0;
        o->f12 = o->f4;
        o->f36 = c->h24 * 0.01f;
        o->f40 = c->h26 * 0.01f;
        o->f44 = c->h28 * 0.01f;
        o->f24 = (int)((float)c->h16 / (float)c->h0);
        o->f32 = c->h18 * 0.01f;
        ret = init_obj_b(o);
    }
    return ret;
}
