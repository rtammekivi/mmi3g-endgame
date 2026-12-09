#include "scp.h"

typedef struct DecInner {
    void *cb;
} DecInner;

typedef struct DecOuter {
    int a[4];
    DecInner *inner;
} DecOuter;

int sDecOuter_SetCb(DecOuter *o, void *cb) __asm__("FUN_000162b4");

int sDecOuter_SetCb(DecOuter *o, void *cb)
{
    int ret = 0;

    if (o == NULL) {
        ret = 2;
    } else if (o->inner == NULL) {
        ret = 2;
    } else if (cb == NULL) {
        ret = 2;
    } else {
        o->inner->cb = cb;
    }
    return ret;
}
