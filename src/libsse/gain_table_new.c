#include "sse.h"
typedef struct {
    float f0;
    int f4;
    short h8, h10, h12, h14, h16, h18, h20, h22, h24, h26, h28, h30, h32, h34, h36, h38, h40;
} Cfg;

typedef struct {
    unsigned f0;
    short h4, h6, h8;
    char p10[26];
    float f36, f40, f44, f48, f52, f56, f60, f64, f68, f72, f76;
    char p80[6];
    short h86, h88, h90, h92, h94, h96, h98, h100, h102;
    char p104[8];
    float f112[15];
    char p172[180];
    short h352;
} Obj;

typedef struct {
    int f0;
    void *f4;
} Out;

extern int mem_bytes(SseMem *m, int n, void **out);
extern int mem_alloc(SseMem *m, int size, int count, void **out);
extern float level_curve(short a, float b);
extern int reset_table(Obj *o, Out *p);
int gain_table_new(SseMem *m, Cfg *c, Obj **pa, Out **pb)
{
    int ret;
    Obj *o = 0;
    Out *p = 0;
    int i;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else {
        *pb = 0;
        *pa = 0;
        ret = mem_bytes(m, 8, (void **)pb);
        p = *pb;
        if (ret == 0) {
            ret = mem_bytes(m, 364, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0)
        ret = mem_alloc(m, (unsigned short)c->h8, 4, &p->f4);
    if (ret == 0) {
        o->h6 = c->h10 + 15;
        o->f0 = (unsigned short)c->h8;
        o->h4 = c->f0;
        o->h88 = c->h12 * 1000 / c->f4;
        o->h90 = c->h14 * 1000 / c->f4;
        o->h90 = o->h90 < c->h8 ? o->h90 : c->h8;
        o->h92 = c->h16 * 1000 / c->f4;
        o->h92 = o->h92 < c->h8 ? o->h92 : c->h8;
        o->f36 = level_curve(c->h18, c->f0);
        o->f40 = level_curve(c->h20, c->f0);
        o->f48 = c->h22;
        o->f52 = c->h24;
        o->f44 = c->h26 * 0.0078125f;
        o->h86 = c->h38;
        o->h8 = 50;
        o->f68 = c->h28 * 0.0078125f;
        o->f72 = c->h30 * 0.0078125f;
        o->f76 = c->h32 * 0.0078125f;
        o->f56 = c->h28 * 0.0078125f;
        o->f60 = c->h30 * 0.0078125f;
        o->f64 = c->h32 * 0.0078125f;
        o->h98 = c->h34;
        o->h100 = c->h36;
        for (i = 1; i <= 15; i++)
            o->f112[i - 1] = 1.0f / i;
        o->h102 = 425000 / c->f4;
        o->h102 = o->h102 > 15 ? 15 : o->h102;
        o->h96 = c->h40 * 1000 / c->f4;
        o->h94 = o->h96;
        o->h352 = 100.0f / c->f0;
        o->h352 = o->h352 > 15 ? 15 : o->h352;
        if (ret == 0)
            ret = reset_table(o, p);
    }
    return ret;
}
