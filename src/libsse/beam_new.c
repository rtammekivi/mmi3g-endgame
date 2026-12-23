#include "sse.h"
typedef struct {
    int f0;
    float f4;
    int f8, f12, f16, f20, f24, f28, f32, f36;
    float f40, f44, f48, f52;
    int f56;
    float f60, f64, f68;
} Cfg;

typedef struct {
    void *f0, *f4;
    char p8[64];
} Row;

typedef struct {
    int f0, f4, f8, f12, f16, f20;
    float f24;
    int f28, f32, f36, f40, f44, f48, f52;
    Row *f56;
    void *f60;
    float f64, f68;
    char p72[4];
    void *f76, *f80, *f84, *f88;
    float f92, f96;
    void *f100;
    int f104;
    void *f108, *f112;
    float f116, f120, f124;
    char p128[8];
    void *f136;
    char p140[4];
} Beam;

typedef struct {
    void *f0;
} Out;

extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern int mem_array(SseMem *m, int n, int size, int count, void **out);
extern int mem_array2(SseMem *m, int n, int k, int size, int count, void **out);
extern int beam_reset(Beam *b);
int beam_new(SseMem *m, Cfg *c, Beam **pa, Out **pb)
{
    int ret;
    Beam *o = 0;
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
            ret = mem_alloc(m, c->f12, 8, &p->f0);
        if (ret == 0) {
            ret = mem_bytes(m, 144, (void **)pa);
            o = *pa;
        }
    }
    if (ret == 0) {
        int i, k, mode;

        k = c->f8 - 1;
        o->f0 = c->f0;
        mode = c->f20;
        o->f4 = c->f8;
        o->f8 = c->f12;
        o->f32 = mode;
        o->f28 = c->f16;
        o->f36 = c->f24;
        o->f40 = c->f28;
        o->f64 = c->f48;
        o->f68 = c->f52;
        o->f92 = c->f40;
        o->f96 = c->f44;
        o->f12 = c->f32;
        o->f16 = c->f36 < k ? c->f36 : k;
        o->f20 = o->f16 - o->f12 + 1;
        o->f24 = c->f4;
        o->f104 = c->f56;
        o->f116 = c->f60;
        o->f120 = c->f64;
        o->f124 = c->f68;
        if (o->f32 == 5 || o->f32 == 6)
            o->f44 = 1;
        else
            o->f44 = 0;
        if (o->f32 == 4) {
            o->f48 = 1;
            o->f52 = c->f16;
        } else {
            o->f48 = 0;
            o->f52 = 0;
        }
        if (o->f48 != 0) {
            ret = mem_alloc(m, o->f52, 72, (void **)&o->f56);
            for (i = 0; ret == 0 && i < o->f52; i++) {
                ret = mem_alloc(m, o->f4, 4, &o->f56[i].f0);
                if (ret == 0)
                    ret = mem_alloc(m, o->f4, 4, &o->f56[i].f4);
            }
            if (ret == 0)
                ret = mem_array(m, o->f28, o->f4, 4, &o->f60);
        }
        if (ret == 0)
            ret = mem_alloc(m, o->f8, 8, &o->f80);
        if (ret == 0 && o->f36 != 1) {
            ret = mem_array(m, o->f28, o->f8, 8, &o->f76);
            if (ret == 0)
                ret = mem_array(m, o->f28, o->f20, 8, &o->f84);
            if (ret == 0)
                ret = mem_array(m, o->f28, o->f20, 8, &o->f88);
        }
        if (ret == 0)
            ret = mem_array(m, o->f28 - 1, o->f4, 8, &o->f100);
        if (ret == 0)
            ret = mem_array2(m, o->f28 - 1, o->f104, o->f4, 8, &o->f108);
        if (ret == 0)
            ret = mem_array2(m, o->f28 - 1, o->f104, o->f4, 8, &o->f112);
        if (ret == 0)
            ret = mem_scratch(m, (3 * o->f4 + 1) / 2, 8, &o->f136);
        if (ret == 0)
            ret = beam_reset(o);
    }
    return ret;
}
