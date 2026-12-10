#include "sse.h"

typedef struct {
    int f0, f4, f8, f12;
    short h16, h18, h20, h22, h24, h26, h28, h30, h32;
    int f36;
    short h40, h42;
    int f44, f48, f52, f56;
    float f60, f64;
    int f68;
} Cfg;

typedef struct {
    int f0;
    void *f4;
    void *f8;
    void *f12;
    void *f16;
    void *f20;
    void *f24;
    void *f28;
    void *f32;
    int pad;
} Lim;

typedef struct {
    long f0, f4, f8, f12;
    int *f16;
    char pad20[8];
    float f28;
    int f32;
    float f36, f40, f44, f48, f52, f56, f60, f64, f68, f72, f76, f80, f84, f88;
    int f92;
    char pad96[16];
    int f112;
    char pad116[20];
} St;

extern int mem_bytes(SseMem *m, int n, void **out);
extern int reset_limits(St *s);

int limits_create(SseMem *m, Cfg *cfg, St **out1, Lim **out2)
{
    int ret = 0;
    St *s = 0;
    Lim *o = 0;
    int n1 = 0;
    int n2 = 0;
    int i;
    int *p;

    if (out1 == 0 || out2 == 0 || cfg == 0)
        ret = 0x101;
    else if (*out1 != 0 && *out2 != 0)
        ret = 0x104;
    else if ((*out1 != 0 && *out2 == 0) || (*out1 == 0 && *out2 != 0))
        ret = 0x101;
    else {
        *out1 = 0;
        *out2 = 0;
        ret = mem_bytes(m, 40, (void **)out2);
        o = *out2;
        if (ret == 0) {
            ret = mem_bytes(m, 136, (void **)out1);
            s = *out1;
        }
        n1 = cfg->f0;
        n2 = cfg->f4;
    }
    if (ret == 0) {
        ret = mem_alloc(m, n2, 8, &o->f8);
        if (ret == 0)
            ret = mem_alloc(m, n2, 4, &o->f28);
        if (ret == 0)
            ret = mem_alloc(m, n1, 4, &o->f24);
        if (ret == 0)
            ret = mem_alloc(m, n1, 4, &o->f32);
        if (ret == 0)
            ret = mem_alloc(m, n1, 4, &o->f16);
        if (ret == 0)
            ret = mem_alloc(m, n1, 4, &o->f12);
        if (ret == 0)
            ret = mem_alloc(m, n1, 4, &o->f20);
        if (ret == 0) {
            o->f0 = cfg->f68;
            ret = mem_alloc(m, cfg->f68, 64, &o->f4);
        }
        if (ret == 0) {
            s->f12 = cfg->f12;
            s->f8 = cfg->f8;
            s->f0 = cfg->f0;
            s->f4 = cfg->f4;
            s->f56 = cfg->h16 * 0.01f;
            s->f60 = cfg->h18 * 0.01f;
            s->f64 = cfg->h20 * 0.01f;
            s->f68 = cfg->h22 * 0.01f;
            s->f72 = cfg->h24 * 0.01f;
            s->f76 = cfg->h26 * 0.01f;
            s->f80 = cfg->h28 * 0.01f;
            s->f84 = cfg->h30 * 0.01f;
            s->f88 = cfg->h32 * 0.01f;
            s->f92 = cfg->f44;
            if (s->f8 == 2)
                s->f112 = cfg->h42;
            if (s->f12 == 2) {
                s->f28 = cfg->f60;
                s->f32 = cfg->f56 > 0 ? cfg->f56 : 1;
                s->f36 = cfg->f36 * 0.01f;
                s->f40 = cfg->h40 * 0.01f;
                s->f44 = cfg->f64;
                s->f48 = cfg->f48 * 0.01f;
                s->f52 = cfg->f52 * 0.01f;
                ret = mem_alloc(m, 21, 4, (void **)&s->f16);
                if (ret == 0) {
                    float k = n1 * 0.05f;
                    p = s->f16;
                    p[0] = ret;
                    for (i = 1; i <= 20; i++)
                        p[i] = (int)(i * k + 0.5f);
                }
            }
            if (ret == 0)
                ret = reset_limits(s);
        }
    }
    return ret;
}
