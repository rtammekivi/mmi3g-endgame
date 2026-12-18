#include "scp.h"

typedef struct PaCoSlot {
    void *pkg;
    int a;
    int state;
} PaCoSlot;

typedef struct PaCo {
    StarRec_PAL_Mutex mutex;
    void (*cb)(void *pkg, void *arg);
    void *cbArg;
    unsigned int count;
    unsigned int channels;
    unsigned int head;
    unsigned int tail;
    unsigned int *totals;
    int a32;
    unsigned int *storeArray;
    unsigned int *releaseArray;
    PaCoSlot *slots;
} PaCo;

int PaCo_Next(PaCo *paco, unsigned int *index) __asm__("FUN_00024ad0");

int PaCo_Reset(PaCo *p, void **out)
{
    int ret = 0;

    if (p == NULL || (out != NULL ? p->cb != NULL : p->cb == NULL)) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(p->mutex) != 0) {
        ret = 7;
    } else {
        if (p->slots[p->tail].state != 0) {
            do {
            if (p->cb != NULL) {
                p->cb(p->slots[p->tail].pkg, p->cbArg);
            } else if (out != NULL) {
                ret = 1;
                *out = p->slots[p->tail].pkg;
            }
            p->slots[p->tail].pkg = NULL;
            p->slots[p->tail].state = 0;
            PaCo_Next(p, &p->tail);
            } while (p->slots[p->tail].state != 0 && p->cb != NULL);
        }
        StarRec_PAL_memset(p->totals, 0, p->channels * 4);
        StarRec_PAL_memset(p->storeArray, 0, p->channels * 4);
        StarRec_PAL_memset(p->releaseArray, 0, p->channels * 4);
        if (StarRec_PAL_MutexSignal(p->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
