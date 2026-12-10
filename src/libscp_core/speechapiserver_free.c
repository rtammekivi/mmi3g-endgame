#include "scp.h"

typedef struct SrvFNode {
    int a0;
    int a4;
    struct SrvFNode *next;
} SrvFNode;

typedef struct SrvFD {
    int a0;
    int pending;
    int a8;
    StarRec_PAL_Mutex mutex;
    int parser;
    StarRec_PAL_Sema sema;
    int a24[4];
    int a40;
    StarRec_PAL_Sema sema2;
    StarRec_PAL_Mutex mutex2;
    SrvFNode *list;
    int a56;
    void *buf;
} SrvFD;

typedef struct SrvFObj {
    int a0[4];
    SrvFD *d;
} SrvFObj;

void sFree_IfEmpty(void *unused, void *p) __asm__("FUN_000376b8");

int sSpeechApiServer_Free(SrvFObj **pp)
{
    SrvFD *d = NULL;
    int ret = 0;
    SrvFNode *n;
    SrvFNode *next;

    if (pp != NULL && *pp != NULL) {
        d = (*pp)->d;
    } else {
        ret = 5;
    }
    if (d != NULL) {
        d->pending = 0;
        d->a40 = 0;
        while (d->list != NULL) {
            n = d->list;
            next = n->next;
            sFree_IfEmpty(d, n);
            d->list = next;
        }
        if (d->parser != 0) {
            if (GCFParse_DeInit(&d->parser) != 0) {
                ret = 2;
            }
            d->parser = 0;
        }
        if (d->sema != NULL) {
            if (StarRec_PAL_SemaDeInit(&d->sema) != 0) {
                ret = 3;
            }
            d->sema = NULL;
        }
        if (d->sema2 != NULL) {
            if (StarRec_PAL_SemaDeInit(&d->sema2) != 0) {
                ret = 3;
            }
            d->sema2 = NULL;
        }
        if (d->mutex != NULL) {
            if (StarRec_PAL_MutexDeInit(&d->mutex) != 0) {
                ret = 4;
            }
            d->mutex = NULL;
        }
        if (d->mutex2 != NULL) {
            if (StarRec_PAL_MutexDeInit(&d->mutex2) != 0) {
                ret = 4;
            }
            d->mutex2 = NULL;
        }
        if (d->buf != NULL) {
            internStarRec_PAL_free(d->buf);
        }
        if (pp != NULL && *pp != NULL) {
            internStarRec_PAL_free(*pp);
            *pp = NULL;
        }
    } else {
        ret = 5;
    }
    return ret;
}
