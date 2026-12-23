#include "sse.h"
typedef struct {
    unsigned short f0, f2, f4, f6;
    int *f8;
    float *f12, *f16;
    short f20;
    int f24, f28;
} Cfg;

typedef struct {
    int f0, f4, f8, f12, f16;
    char p20[4];
    float *f24, *f28, *f32;
    void *f36;
    int *f40;
    void *f44;
    char p48[12];
    int f60, f64;
    short f68;
    float f72;
    char p76[8];
} Obj;

typedef struct {
    Complex *f0;
    char p4[12];
} Out;

extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern int vec_new(SseMem *m, int n, void **out);
extern void fill_one(float *p, float v, int n);
extern int get_word(int *p, int *out);
extern void overlap_mul(int a, int b, int c, int d, int e, float *f, float *g, void *h);
extern void transform_copy(int *t, int n, void *in, Complex *out);
extern void vec_sum(float *acc, const float *a, int n);
extern int reset_state(Obj *o);
#define ABS(x) ((x) > 0.0f ? (x) : -(x))
int overlap_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    float sum;
    int limit;
    Obj *o = 0;
    Out *p = 0;
    int size = 0;
    int ret = 0;
    int half = 0;
    int bins = 0;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else {
        *pa = 0;
        *pb = 0;
        half = c->f4;
        bins = c->f6;
        if (c->f2 > (int)(3 * half >> 2))
            ret = 0x112;
        else if (c->f12 == 0)
            ret = 0x116;
        else if ((int)c->f12[2] != half)
            ret = 0x114;
        else if ((int)c->f12[3] < c->f2)
            ret = 0x112;
        else if (c->f24 < 0 || c->f24 > 500 || c->f28 < 0 || c->f28 > 500)
            ret = 0x10f;
        else {
            size = (int)c->f12[1];
            if (size != half && size != 2 * half && size != 3 * half)
                ret = 0x115;
        }
        if (ret == 0) {
            ret = mem_bytes(m, 16, (void **)pb);
            p = *pb;
        }
        if (ret == 0)
            ret = mem_alloc(m, bins, 8, (void **)&p->f0);
        if (ret == 0) {
            ret = mem_bytes(m, 84, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        int i, hold;
        float level;

        o->f68 = c->f20;
        o->f4 = c->f2;
        o->f8 = half;
        o->f12 = bins;
        o->f16 = size;
        o->f0 = c->f0;
        o->f28 = &c->f12[(int)c->f12[0]];
        o->f60 = c->f24 * o->f0 / 1000;
        o->f64 = c->f28 * o->f0 / 1000;
        if (o->f60 > o->f64)
            o->f64 = o->f60;
        ret = mem_alloc(m, size + o->f64, 4, (void **)&o->f24);
        if (ret == 0)
            ret = mem_scratch(m, half + 1, 4, (void **)&o->f44);
        if (ret == 0 && c->f16 != 0) {
            o->f32 = &c->f16[(int)c->f16[0]];
            ret = vec_new(m, (int)*o->f32, &o->f36);
        }
        o->f40 = c->f8;
        if (ret == 0 && (get_word(o->f40, &limit) != 0 || limit < o->f8))
            ret = 0x114;
        if (ret == 0) {
            fill_one(o->f24, 1.0f, o->f16);
            overlap_mul(0, o->f4, 0, o->f8, o->f16, o->f28, o->f24, o->f44);
            transform_copy(o->f40, o->f8, o->f44, p->f0);
            sum = 0.0f;
            vec_sum(&sum, o->f28, o->f16);
            level = 0.0f;
            for (i = 0; i < o->f12; i++)
                level += ABS(p->f0[i].re) + ABS(p->f0[i].im);
            if (sum != 0.0f)
                o->f72 = level / sum;
        }
        if (ret == 0)
            ret = reset_state(o);
    }
    return ret;
}
