#include "sse.h"

typedef struct {
    char pad0[0x30];
    int f30;
    char pad34[0x120 - 0x34];
    void **f120;
    void ***f124;
    void ***f128;
    void **f12c;
    void *f130;
    void **f134;
    void *f138;
    void *f13c;
    void ***f140;
    void ***f144;
    void *f148;
    void *f14c;
    void **f150;
    void **f154;
    void *f158;
    void **f15c;
    void *f160;
    void *f164;
    void *f168;
    void **f16c;
    void **f170;
    void **f174;
    void **f178;
    void **f17c;
    void **f180;
    void *f184;
    void **f188;
    void *f18c;
    void *f190;
    void *f194;
    void *f198;
    void **f19c;
    void *f1a0;
    void **f1a4;
    void *f1a8;
    char pad1ac[0x1c4 - 0x1ac];
    int f1c4;
    char pad1c8[0x1e8 - 0x1c8];
    void *f1e8;
    char pad1ec[0x1f0 - 0x1ec];
    void *f1f0;
    char pad1f4[0x20c - 0x1f4];
    void *f20c;
    char pad210[0x214 - 0x210];
    void *f214;
    void **f218;
} Core;

typedef struct {
    int f0;
    void *f4;
} CoreWork;

void pool_free(SseMem *m, void *p);
void free_all(SseMem *m, int n, void **arr);
void free_all2(SseMem *m, int n, int k, void ***arr);
void call_27180(SseMem *m, void *p);

int release_core(SseMem *m, Core **po, CoreWork **pw)
{
    Core *o;
    int i;

    if (pw != 0 && *pw != 0) {
        CoreWork *w = *pw;

        pool_free(m, w->f4);
        pool_free(m, w);
        *pw = 0;
    }
    if (po == 0 || *po == 0)
        return 0;
    o = *po;
    if (o->f218 != 0) {
        for (i = 0; i < 32; i++)
            pool_free(m, o->f218[i]);
        pool_free(m, o->f218);
    }
    free_all(m, o->f30, o->f120);
    free_all2(m, o->f1c4, o->f30, o->f124);
    free_all2(m, o->f1c4, o->f30, o->f128);
    free_all(m, o->f1c4, o->f134);
    free_all(m, o->f1c4, o->f150);
    free_all(m, o->f1c4, o->f15c);
    free_all(m, o->f1c4, o->f154);
    free_all(m, o->f1c4, o->f16c);
    free_all(m, o->f1c4, o->f170);
    free_all(m, o->f1c4, o->f174);
    free_all2(m, o->f1c4, 2, o->f140);
    free_all2(m, o->f1c4, 2, o->f144);
    free_all(m, o->f1c4, o->f178);
    free_all(m, o->f1c4, o->f17c);
    free_all(m, o->f1c4, o->f188);
    free_all(m, o->f1c4, o->f180);
    free_all(m, o->f1c4, o->f19c);
    pool_free(m, o->f1e8);
    pool_free(m, o->f1f0);
    pool_free(m, o->f158);
    pool_free(m, o->f160);
    pool_free(m, o->f164);
    pool_free(m, o->f168);
    pool_free(m, o->f14c);
    free_all(m, o->f1c4, o->f12c);
    pool_free(m, o->f130);
    pool_free(m, o->f138);
    pool_free(m, o->f13c);
    pool_free(m, o->f184);
    pool_free(m, o->f1a0);
    free_all(m, o->f1c4, o->f1a4);
    pool_free(m, o->f1a8);
    pool_free(m, o->f18c);
    pool_free(m, o->f190);
    pool_free(m, o->f194);
    pool_free(m, o->f198);
    pool_free(m, o->f20c);
    pool_free(m, o->f148);
    call_27180(m, o->f214);
    pool_free(m, o);
    *po = 0;
    return 0;
}
