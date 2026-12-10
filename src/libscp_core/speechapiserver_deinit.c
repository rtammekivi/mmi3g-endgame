#include "scp.h"

typedef struct SrvVt2 {
    int a0;
    int (*stop)(void *arg);
} SrvVt2;

typedef struct SrvVt {
    int a0;
    int a4;
    SrvVt2 *v;
} SrvVt;

typedef struct SrvD {
    StarRec_PAL_Thread thread;
    int a4;
    int a8[3];
    StarRec_PAL_Sema sema;
    int a24;
    int a28[1];
    SrvVt *vt;
    StarRec_PAL_Thread thread2;
    int a40;
    StarRec_PAL_Sema sema2;
    int a48[2];
    int a56;
} SrvD;

typedef struct SrvObj {
    int a0;
    int a4;
    int a8;
    int a12;
    SrvD *d;
} SrvObj;

int sSpeechApiServer_Free(SrvObj **pp) __asm__("FUN_00037b20");

int SpeechApiServer_DeInit(SrvObj **pp)
{
    SrvD *d = NULL;
    int tmp = 0;
    int ret = 0;
    int rc;

    if (pp == NULL || *pp == NULL) {
        ret = 2;
    } else {
        d = (*pp)->d;
        if (d->vt->v->stop(&d->a28) != 0) {
            return 4;
        }
        d->a56 = 1;
        if (d->thread != NULL) {
            d->a4 = ret;
            if (d->sema != NULL) {
                StarRec_PAL_SemaSignal(d->sema);
            }
            if (StarRec_PAL_ThreadWait(d->thread, (int)&tmp) != 0) {
                ret = 4;
            }
            if (StarRec_PAL_ThreadDeInit(&d->thread) != 0) {
                ret = 4;
            }
        }
        if (d->thread2 != NULL) {
            d->a40 = 0;
            if (d->sema2 != NULL) {
                StarRec_PAL_SemaSignal(d->sema2);
            }
            if (StarRec_PAL_ThreadWait(d->thread2, (int)&tmp) != 0) {
                ret = 4;
            }
            if (StarRec_PAL_ThreadDeInit(&d->thread2) != 0) {
                ret = 4;
            }
        }
        (*pp)->a4 = 0;
        (*pp)->a8 = 0;
        (*pp)->a0 = 0;
        (*pp)->a12 = 0;
        if (sSpeechApiServer_Free(pp) != 0) {
            ret = 0;
        }
    }
    return ret;
}
