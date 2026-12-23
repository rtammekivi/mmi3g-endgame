#include "sse.h"

typedef struct {
    unsigned short n, rows, kind, step, extra;
    char p10[2];
    int pairs, spare;
    int f20;
    float f24, f28;
    const float *b, *a;
    short h40, h42, h44, h46, h48, h50, h52, h54, h56, h58, h60, h62, h64, h66, h68, h70, h72, h74, h76, h78, h80,
        h82, h84, h86, h88, h90, h92, h94;
    void *table;
} Cfg;

typedef struct {
    unsigned f0, f4, f8;
    int f12;
    float f16, f20, f24;
    int f28;
    float f32, f36, f40, f44, f48, f52, f56, f60, f64, f68;
    unsigned f72, f76;
    float f80, f84, f88, f92, f96;
    unsigned f100;
    float f104, f108, f112;
    int f116;
    float f120, f124, f128;
    float f132, f136, f140, f144, f148, f152;
    int f156;
    void *f160;
    void *f164;
    void *f168, *f172, *f176, *f180;
    char p184[16];
    int f200;
    char p204[4];
    char p208[4];
    void *f212, *f216;
    char p220[4];
    void *f224;
} Obj;

typedef struct {
    void *p;
} Out;

extern int mem_array(SseMem *m, int n, int size, int count, void **out);
extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern float level_exp(float x);
extern float level_curve(short n, float x);
extern float db_to_gain(short a, float b);
extern float filter_coherence(const float *x, const float *h, int n);
extern int gain_table_new(SseMem *m, void *c, void **pa, void **pb);
extern int reset_gains(Obj *o);

#define MIN(a, b) ((b) < (a) ? (b) : (a))

int gains_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    int ret;
    Obj *o = 0;
    Out *out = 0;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else if (c->a == 0 || c->b == 0)
        ret = 0x116;
    else {
        *pa = 0;
        *pb = 0;
        ret = mem_bytes(m, sizeof(Out), (void **)pb);
        out = *pb;
        if (ret == 0)
            ret = mem_alloc(m, c->rows, 8, &out->p);
        if (ret == 0) {
            ret = mem_bytes(m, sizeof(Obj), (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        unsigned last;
        const unsigned n = c->n;
        float x;
        last = n - 1;
        o->f0 = n;
        o->f4 = c->rows;
        o->f8 = c->extra + 15;
        o->f12 = c->f20;
        o->f20 = c->f24;
        o->f24 = c->f28;
        o->f200 = (int)(130.0f / c->f24);
        o->f16 = level_exp((float)c->h50);
        o->f48 = o->f16;
        o->f52 = (float)c->h52 * 7.6293954e-06f;
        o->f56 = level_exp((float)c->h54);
        o->f60 = db_to_gain(c->h56, c->f28);
        o->f72 = (unsigned)((float)c->h62 / c->f24);
        o->f76 = (unsigned)((float)c->h64 / c->f24);
        o->f76 = MIN(last, o->f76);
        o->f64 = level_exp((float)c->h58 * 2.0f);
        o->f68 = level_exp((float)c->h60 * 2.0f);
        o->f28 = c->h40;
        o->f32 = level_curve(c->h42, c->f24);
        o->f36 = level_curve(c->h44, c->f24);
        o->f40 = level_curve(c->h46, c->f28);
        o->f44 = level_curve(c->h48, c->f28);
        o->f80 = level_exp((float)c->h66);
        o->f84 = level_exp((float)c->h68);
        o->f88 = (float)c->h70 * 7.6293954e-06f;
        o->f92 = level_exp((float)c->h72);
        o->f96 = (float)c->h74 * c->f24 * 9.536743e-07f;
        o->f100 = (unsigned)((float)c->h76 / c->f24);
        o->f100 = MIN(last, o->f100);
        o->f104 = level_exp((float)c->h78);
        x = 1.0f;
        if ((int)c->a[0] > 8 && (int)c->b[0] > 8)
            x = filter_coherence(c->a, c->b, c->step);
        else {
            switch ((int)c->a[1]) {
            case 0x100:
                switch (c->kind) {
                case 64:
                    x = 1.7f;
                    break;
                case 72:
                    x = 1.6f;
                    break;
                case 128:
                    x = 1.16f;
                    break;
                }
                break;
            case 0x200:
                switch (c->kind) {
                case 96:
                    x = 1.39f;
                    break;
                case 128:
                    x = 1.7f;
                    break;
                case 144:
                    x = 1.6f;
                    break;
                case 256:
                    x = 1.16f;
                    break;
                }
                break;
            case 0x300:
                x = 1.25f;
                break;
            case 0x400:
                x = 1.39f;
                break;
            case 0x600:
                x = 1.25f;
                break;
            }
            if (x == 1.0f)
                x = filter_coherence(c->a, c->b, c->step);
        }
        o->f112 = x;
        o->f108 = x * level_exp((float)c->h80);
        o->f116 = c->h82;
        o->f136 = (float)c->h86;
        o->f140 = (float)c->h88;
        o->f144 = (float)c->h90;
        o->f120 = level_exp(o->f136 * 2.0f);
        o->f120 = MIN(4096.0f, o->f120);
        o->f124 = level_exp(o->f140 * 2.0f);
        o->f124 = MIN(4096.0f, o->f124);
        o->f128 = level_exp(o->f144 * 2.0f);
        o->f128 = MIN(4096.0f, o->f128);
        o->f132 = 50.0f;
        o->f148 = level_exp((float)c->h92 * 2.0f);
        o->f152 = level_exp((float)c->h94);
        o->f156 = c->h84;
        if (c->pairs != 0)
            ret = mem_array(m, 2, n, 4, &o->f164);
        if (ret == 0)
            ret = mem_alloc(m, n, 4, &o->f160);
        if (ret == 0)
            ret = mem_alloc(m, n, 4, &o->f176);
        if (ret == 0)
            ret = mem_alloc(m, n, 4, &o->f168);
        if (ret == 0)
            ret = mem_scratch(m, n, 4, &o->f180);
        if (ret == 0 && c->spare != 0)
            ret = mem_alloc(m, n, 4, &o->f172);
        if (ret == 0 && c->table != 0)
            ret = gain_table_new(m, c->table, &o->f216, &o->f212);
        if (ret == 0)
            ret = mem_alloc(m, n, 1, &o->f224);
        if (ret == 0)
            ret = reset_gains(o);
    }
    return ret;
}
