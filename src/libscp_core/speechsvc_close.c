#include "scp.h"

typedef struct SpData {
    StarRec_PAL_Thread thread1;
    int run1;
    StarRec_PAL_Sema sema1;
    StarRec_PAL_Thread thread2;
    int run2;
    StarRec_PAL_Sema sema2;
    int a24[2];
    int state;
} SpData;

typedef struct SpHandle {
    int a0;
    int a4;
    int a8;
    int a12;
    SpData *d;
} SpHandle;

typedef struct SpOuter {
    SpHandle *h;
} SpOuter;

int sSpSvc_Release(SpOuter *o) __asm__("FUN_00038b2c");
int sSpSvc_Close(SpOuter *o) __asm__("FUN_00038fec");

int sSpSvc_Close(SpOuter *o)
{
    SpData *d = NULL;
    int tmp = 0;
    int ret = 0;

    if (o == NULL) {
        ret = 2;
    } else if (o->h == NULL) {
        ret = 2;
    } else {
        d = o->h->d;
        d->state = 4;
        if (d->thread1 != NULL && d->sema1 != NULL) {
            d->run1 = 0;
            StarRec_PAL_SemaSignal(d->sema1);
            if (StarRec_PAL_ThreadWait(d->thread1, (int)&tmp) != 0) {
                ret = 4;
            }
            if (StarRec_PAL_ThreadDeInit(&d->thread1) != 0) {
                ret = 4;
            }
        }
        if (d->thread2 != NULL && d->sema2 != NULL) {
            d->run2 = 0;
            StarRec_PAL_SemaSignal(d->sema2);
            if (StarRec_PAL_ThreadWait(d->thread2, (int)&tmp) != 0) {
                ret = 4;
            }
            if (StarRec_PAL_ThreadDeInit(&d->thread2) != 0) {
                ret = 4;
            }
        }
        o->h->a4 = 0;
        o->h->a8 = 0;
        o->h->a0 = 0;
        o->h->a12 = 0;
        if (sSpSvc_Release(o) != 0) {
            ret = 4;
        }
    }
    return ret;
}
