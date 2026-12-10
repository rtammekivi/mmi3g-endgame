#include "scp.h"

typedef struct PoolIf {
    int (*fn0)(struct PoolIf *s);
    int (*fn1)(struct PoolIf *s);
} PoolIf;

typedef struct PoolState {
    int a0;
    int f4;
    StarRec_PAL_Sema semA;
    int a12;
    int f16;
    StarRec_PAL_Sema semB;
    int a24[2];
    int mode;
    PoolIf *impl;
    int (*destroy)(PoolIf **impl);
} PoolState;

typedef struct PoolOwner {
    int a[4];
    PoolState *state;
} PoolOwner;

int sPool_Shutdown(PoolOwner *o) __asm__("FUN_00038d30");

int sPool_Shutdown(PoolOwner *o)
{
    int ret = 0;
    PoolState *p;

    if (o == NULL) {
        return 2;
    }
    p = o->state;
    p->mode = 3;
    p->f4 = 0;
    p->f16 = 0;
    if (p->impl != NULL) {
        if (p->impl->fn1(p->impl) != 0) {
            ret = 4;
        }
        if (p->destroy(&p->impl) != 0) {
            ret = 4;
        }
    }
    if (p == NULL || p->semA == NULL) {
        ret = 2;
    } else if (StarRec_PAL_SemaSignal(p->semA) != 0) {
        ret = 4;
    }
    if (p == NULL || p->semB == NULL) {
        ret = 2;
    } else if (StarRec_PAL_SemaSignal(p->semB) != 0) {
        ret = 4;
    }
    return ret;
}
