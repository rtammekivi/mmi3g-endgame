#include "scp.h"

typedef struct SrJob {
    int a0[2];
    struct SrJob *next;
} SrJob;

typedef struct SrData {
    int a0[2];
    StarRec_PAL_Sema sema1;
    int a12[2];
    StarRec_PAL_Sema sema2;
    void *parser;
    int a28[4];
    void *buffer;
    int a48[2];
    StarRec_PAL_Mutex mutex;
    SrJob *jobs;
} SrData;

typedef struct SrHandle {
    int a0[4];
    SrData *d;
} SrHandle;

void sMsg_Dispose(SrData *o, SrJob *m) __asm__("FUN_00038400");

int sSpSvc_Release(SrHandle **pp) __asm__("FUN_00038b2c");

int sSpSvc_Release(SrHandle **pp)
{
    int ret = 0;
    SrData *d = NULL;
    SrJob *job;

    if (pp != NULL && *pp != NULL) {
        d = (*pp)->d;
    } else {
        ret = 4;
    }
    if (d != NULL) {
        while (d->jobs != NULL) {
            job = d->jobs;
            d->jobs = job->next;
            sMsg_Dispose(d, job);
        }
        if (d->parser != NULL) {
            if (GCFParse_DeInit(&d->parser) != 0) {
                ret = 5;
            }
            d->parser = NULL;
        }
        if (d->sema1 != NULL) {
            if (StarRec_PAL_SemaDeInit(&d->sema1) != 0) {
                ret = 6;
            }
            d->sema1 = NULL;
        }
        if (d->sema2 != NULL) {
            if (StarRec_PAL_SemaDeInit(&d->sema2) != 0) {
                ret = 6;
            }
            d->sema2 = NULL;
        }
        if (d->mutex != NULL) {
            if (StarRec_PAL_MutexDeInit(&d->mutex) != 0) {
                ret = 7;
            }
            d->mutex = NULL;
        }
        if (d->buffer != NULL) {
            internStarRec_PAL_free(d->buffer);
        }
        if (pp != NULL && *pp != NULL) {
            internStarRec_PAL_free(*pp);
            *pp = NULL;
        }
    } else {
        ret = 4;
    }
    return ret;
}
