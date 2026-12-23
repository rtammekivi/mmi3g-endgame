#include "sse.h"

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    void *f14;
    void *f18;
    void *f1c;
    void *f20;
    char pad24[0x60 - 0x24];
} Row;

typedef struct {
    char pad0[0xe];
    unsigned short fe;
    char pad10[0x1a - 0x10];
    unsigned short f1a;
    char pad1c[0xcc - 0x1c];
    void *fcc;
    char padd0[0xe4 - 0xd0];
    unsigned short fe4;
    unsigned short fe6;
    unsigned short fe8;
    unsigned short fea;
    unsigned short fec;
    char padee[0x10c - 0xee];
} SseConfig;

typedef struct {
    int magic;
    SseConfig cfg;
    Row *rows;
    char pad114[0x134 - 0x114];
    char f134[0x218 - 0x134];
    SseMem *mem;
    void **f21c;
    void **f220;
    void **f224;
    void **f228;
    void *f22c;
    void *f230;
    void **f234;
    void **f238;
    void **f23c;
    void **f240;
    void *f244;
    void *f248;
    int f24c;
    int f250;
    void *f254;
    void *f258;
    void *f25c;
    void *f260;
    void *f264;
    void *f268;
    void *f26c;
    void *f270;
    void *f274;
    void *f278;
    void *f27c;
    void *f280;
    void *f284;
    void *f288;
    void *f28c;
    void *f290;
    void *f294;
    void *f298;
    void **f29c;
    void **f2a0;
    void *f2a4;
    void **f2a8;
    void *f2ac;
    void *f2b0;
    void *f2b4;
    void *f2b8;
    void **f2bc;
    int f2c0;
    void **f2c4;
    void *f2c8;
    void *f2cc;
} SseHandle;

typedef struct {
    int f0;
    int f4;
    void **f8;
    void **fc;
    void *f10;
} Names;

void free_all(SseMem *m, int n, void **arr);
void pool_free(SseMem *m, void *p);
int mem_destroy(SseMem **pp);
int filter_free(SseMem *mem, void **p, void **q);
int filter_release(SseMem *mem, void **p, void **q);
int release_obj(SseMem *mem, void **p);
int release_obj10(SseMem *mem, void **p, void **q);
int release_obj11(SseMem *mem, void **p, void **q);
int release_obj12(SseMem *mem, void **p, void **q);
int release_obj13(SseMem *mem, void **p, void **q);
int release_obj14(SseMem *mem, void **p, void **q);
int release_obj15(SseMem *mem, void **p, void **q);
int release_obj2(SseMem *mem, void **p, void **q);
int release_core(SseMem *mem, void **p, void **q);
int release_obj5(SseMem *mem, void **p, void **q);
int release_obj6(SseMem *mem, void **p, void **q);
int release_obj7(SseMem *mem, void **p, void **q);
int release_obj8(SseMem *mem, void **p, void **q);
int release_reader(SseMem *mem, void **p, void **q);
int release_slots(SseMem *mem, void **p, void **q);

static __inline__ void free_rows(SseHandle *h)
{
    if (h->rows != 0) {
        const int n = h->cfg.f1a + 1;
        SseMem *mem = h->mem;
        int i;

        if (n > 1)
            for (i = 0; i < n; i++) {
                Row *r = &h->rows[i];

                pool_free(mem, r->f0);
                pool_free(mem, r->f4);
                pool_free(mem, r->f8);
                pool_free(mem, r->fc);
                pool_free(mem, r->f10);
                pool_free(mem, r->f14);
                pool_free(mem, r->f18);
                pool_free(mem, r->f20);
                pool_free(mem, r->f1c);
            }
        pool_free(mem, h->rows);
    }
}

extern const char g_empty[] __attribute__((visibility("hidden")));

int sseDeInit(SseHandle **ph, Names **pn)
{
    int ret = 0;
    SseHandle *h = 0;
    SseMem *mem = 0;
    SseConfig *c;
    int i;

    if (ph != 0 && *ph != 0) {
        const int magic = (*ph)->magic;

        if (magic != 0xe6702f && magic != 0x14fe042 && magic != 0xa96709)
            ret = 0x105;
        else {
            h = *ph;
            mem = h->mem;
        }
    }
    if (ret == 0 && pn != 0 && *pn != 0) {
        Names *e = *pn;

        if (h != 0) {
            free_all(mem, e->f0, e->f8);
            free_all(mem, e->f4, e->fc);
            pool_free(mem, e->f10);
            pool_free(mem, e);
            *pn = 0;
        } else
            ret = 0x105;
    }
    if (ret == 0 && h != 0 && ph != 0) {
        c = &h->cfg;
        StarRec_PAL_strncpy(h->f134, g_empty, 200);
        pool_free(mem, c->fcc);
        if (h->f21c != 0 && h->f224 != 0)
            for (i = 0; i < c->fe; i++)
                if (release_obj10(mem, &h->f21c[i], &h->f224[i]) != 0)
                    ret = 0x106;
        pool_free(mem, h->f21c);
        pool_free(mem, h->f224);
        if (h->f220 != 0 && h->f228 != 0)
            for (i = 0; i < c->fe4; i++)
                if (release_obj10(mem, &h->f220[i], &h->f228[i]) != 0)
                    ret = 0x106;
        pool_free(mem, h->f220);
        pool_free(mem, h->f228);
        if (release_obj8(mem, &h->f254, &h->f258) != 0)
            ret = 0x106;
        if (filter_release(mem, &h->f25c, &h->f260) != 0)
            ret = 0x106;
        if (filter_release(mem, &h->f264, &h->f268) != 0)
            ret = 0x106;
        if (release_obj15(mem, &h->f26c, &h->f270) != 0)
            ret = 0x106;
        if (release_obj15(mem, &h->f274, &h->f278) != 0)
            ret = 0x106;
        if (release_obj6(mem, &h->f27c, &h->f280) != 0)
            ret = 0x106;
        if (release_obj14(mem, &h->f284, &h->f288) != 0)
            ret = 0x106;
        if (release_core(mem, &h->f28c, &h->f290) != 0)
            ret = 0x106;
        if (h->f29c != 0 && h->f2a0 != 0)
            for (i = 0; i < c->fe8; i++)
                if (release_obj13(mem, &h->f29c[i], &h->f2a0[i]) != 0)
                    ret = 0x106;
        pool_free(mem, h->f29c);
        pool_free(mem, h->f2a0);
        pool_free(mem, h->f2a4);
        if (h->f2a8 != 0)
            for (i = 0; i < c->fe8; i++)
                if (release_obj(mem, &h->f2a8[i]) != 0)
                    ret = 0x106;
        pool_free(mem, h->f2a8);
        if (h->f2ac != 0)
            if (release_obj11(mem, &h->f2ac, &h->f2b0) != 0)
                ret = 0x106;
        if (release_obj12(mem, &h->f22c, &h->f230) != 0)
            ret = 0x106;
        if (h->f23c != 0 && h->f240 != 0)
            for (i = 0; i < c->fec; i++)
                if (release_obj2(mem, &h->f23c[i], &h->f240[i]) != 0)
                    ret = 0x106;
        pool_free(mem, h->f23c);
        pool_free(mem, h->f240);
        if (h->f234 != 0 && h->f238 != 0)
            for (i = 0; i < c->fec; i++)
                if (release_obj5(mem, &h->f234[i], &h->f238[i]) != 0)
                    ret = 0x106;
        pool_free(mem, h->f234);
        pool_free(mem, h->f238);
        if (release_slots(mem, &h->f244, &h->f248) != 0)
            ret = 0x106;
        if (release_obj7(mem, &h->f298, &h->f294) != 0)
            ret = 0x106;
        if (filter_free(mem, &h->f2b4, &h->f2b8) != 0)
            ret = 0x106;
        release_reader(mem, &h->f2c8, &h->f2cc);
        free_rows(h);
        if (h->f2bc != 0) {
            for (i = 0; i < 32; i++)
                pool_free(mem, h->f2bc[i]);
            pool_free(mem, h->f2bc);
        }
        free_all(mem, 20, h->f2c4);
        pool_free(mem, h);
        *ph = 0;
        mem_destroy(&mem);
    }
    return ret;
}
