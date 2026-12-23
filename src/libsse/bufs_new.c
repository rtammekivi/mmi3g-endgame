#include "sse.h"
typedef struct {
    float *f0;
    short f4;
} Vec;

typedef struct {
    char p0[14];
    unsigned short f14, f16, f18, f20, f22;
    char p24[180];
    int *f204;
    char p208[8];
    unsigned short f216, f218, f220, f222, f224, f226, f228, f230, f232;
} Cfg;

typedef struct {
    int f0, f4, f8, f12, f16, f20, f24, f28, f32;
    char p36[12];
    void *f48, *f52, *f56, *f60, *f64;
    int *f68;
    void *f72, *f76, *f80;
    char p84[32];
    char f116;
    char p117[39];
    Vec *f156;
    const short *f160;
    char p164[36];
    Vec *f200;
    const short *f204;
    char f208, f209;
    const short *f212;
} Obj;

typedef struct {
    void *f0, *f4;
    char *f8, *f12;
} Out;

extern int vec_new2(SseMem *m, int n, Vec **out);
extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern int get_word(int *p, int *out);
extern int clear_bufs(Obj *o);
static const short k16000[] = {2, 7, 1, 14, 713, 0, -713, -29981, 16095};
static const short k12000[] = {2, 7, 1, 14, 713, 0, -713, -28033, 15989};
static const short k11025[] = {2, 7, 1, 14, 713, 0, -713, -27185, 15951};
static const short k8000[] = {2, 7, 1, 14, 800, 0, -800, -22766, 15816};
int bufs_new(SseMem *m, const Cfg *c, Obj **pa, Out **pb)
{
    int ret = 0;
    Obj *o;
    Out *p;
    int limit;

    if (pa == 0 || pb == 0 || c == 0)
        ret = 0x101;
    else if (*pa != 0 && *pb != 0)
        ret = 0x104;
    else if ((*pa != 0 && *pb == 0) || (*pa == 0 && *pb != 0))
        ret = 0x101;
    else {
        *pa = 0;
        *pb = 0;
        if (ret == 0) {
            ret = mem_bytes(m, 216, (void **)pa);
            o = *pa;
        }
        if (ret == 0) {
            int size;

            o->f8 = c->f22;
            o->f12 = c->f218;
            o->f0 = c->f20;
            o->f4 = c->f216;
            o->f16 = c->f222;
            o->f20 = c->f224;
            size = o->f16 * 4;
            o->f24 = c->f14;
            o->f28 = c->f228;
            o->f32 = c->f232;
            o->f68 = c->f204;
            if (get_word(o->f68, &limit) != 0 || limit < o->f16)
                ret = 0x114;
            switch (c->f216) {
            case 8000:
                o->f212 = k8000;
                break;
            case 12000:
                o->f212 = k12000;
                break;
            case 16000:
                o->f212 = k16000;
                break;
            case 11025:
                o->f212 = k11025;
                break;
            default:
                o->f212 = k11025;
                break;
            }
            if (ret == 0 && o->f212 != 0) {
                const short *const t = o->f212 + o->f212[0];
                const int n = *t;

                o->f160 = t;
                o->f204 = t;
                vec_new2(m, n, &o->f156);
                ret = vec_new2(m, n, &o->f200);
            }
            if (ret == 0)
                ret = mem_alloc(m, size, 2, &o->f56);
            if (ret == 0)
                ret = mem_alloc(m, o->f20, 8, &o->f64);
            if (ret == 0)
                ret = mem_alloc(m, size, 4, &o->f60);
            if (ret == 0)
                ret = mem_alloc(m, c->f218, 2, &o->f48);
            if (ret == 0)
                ret = mem_alloc(m, c->f218, 2, &o->f52);
            o->f116 = 0;
            if (ret == 0)
                ret = mem_alloc(m, 9, 4, &o->f76);
            if (ret == 0)
                ret = mem_alloc(m, 9, 4, &o->f80);
            if (ret == 0)
                ret = mem_scratch(m, o->f20 * 2, 8, &o->f72);
            if (ret == 0) {
                ret = mem_bytes(m, 16, (void **)pb);
                p = *pb;
            }
            if (ret == 0) {
                p->f8 = &o->f208;
                p->f12 = &o->f209;
                p->f0 = o->f48;
                p->f4 = o->f52;
                ret = clear_bufs(o);
            }
        }
    }
    return ret;
}
