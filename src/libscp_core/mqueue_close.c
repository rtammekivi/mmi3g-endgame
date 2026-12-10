#include "scp.h"

typedef struct QcQueue {
    int mode;
    int a4;
    void *qs;
    void *qr;
    void *buf1;
    void *buf2;
    int a24;
    void *p28;
    void *p32;
    int a36[4];
    int a52;
    StarRec_PAL_Mutex mutex;
} QcQueue;

typedef struct QcOwner {
    int a[7];
    QcQueue *q;
} QcOwner;

int starRec_PAL_PosixQueuesGetCurrentMessageNumber(void *q, unsigned int *n);
int starRec_PAL_PosixQueuesClose(void *q);
int starRec_PAL_PosixQueuesDestroy(void *q);
int sQueue_SendClose(QcQueue *o, void *q) __asm__("FUN_000398f0");
int sMQueue_Close(QcOwner *owner) __asm__("FUN_00039b58");

int sMQueue_Close(QcOwner *owner)
{
    int ret = 0;
    QcQueue *q;
    QcQueue *t;
    unsigned int i;
    unsigned int n;
    int rc;

    if (owner == NULL || (t = owner->q) == NULL) {
        ret = 4;
    } else {
        q = t;
        if (q->qr != NULL) {
            if (q->mode == 1) {
                i = 0;
                n = 1;
                do {
                    rc = starRec_PAL_PosixQueuesGetCurrentMessageNumber(q->qr, &n);
                    if (rc == 0) {
                        rc = sQueue_SendClose(q, q->qr);
                    }
                    i++;
                } while (i < n && rc == 0);
            } else {
                sQueue_SendClose(t, t->qr);
            }
            if (starRec_PAL_PosixQueuesClose(&q->qr) != 0) {
                ret = 7;
            }
        }
        if (q->qs != NULL) {
            if (q->mode == 1 && sQueue_SendClose(q, q->qs) != 0) {
                ret = 7;
            }
            if (q->mutex != NULL && StarRec_PAL_MutexWait(q->mutex) != 0) {
                ret = 7;
            }
            if (starRec_PAL_PosixQueuesClose(&q->qs) != 0) {
                ret = 7;
            }
            if (q->mutex != NULL && StarRec_PAL_MutexSignal(q->mutex) != 0) {
                ret = 7;
            }
        }
        q->qr = NULL;
        q->qs = NULL;
        if (q->buf1 != NULL) {
            if (q->mode != 2) {
                starRec_PAL_PosixQueuesDestroy(q->buf1);
            }
            internStarRec_PAL_free(q->buf1);
            q->buf1 = NULL;
        }
        if (q->buf2 != NULL) {
            if (q->mode != 2) {
                starRec_PAL_PosixQueuesDestroy(q->buf2);
            }
            internStarRec_PAL_free(q->buf2);
            q->buf2 = NULL;
        }
        q->mode = 0;
        if (q->p28 != NULL) {
            internStarRec_PAL_free(q->p28);
            q->p28 = NULL;
        }
        if (q->p32 != NULL) {
            internStarRec_PAL_free(q->p32);
            q->p32 = NULL;
        }
        if (q->a52 != 0) {
            internStarRec_PAL_free((void *)q->a52);
            q->p28 = NULL;
        }
    }
    return ret;
}
