#include "scp.h"

typedef struct PaCo {
    StarRec_PAL_Mutex mutex;
    void *cb;
    int a8;
    int a12;
    unsigned int channels;
    int a20;
    int a24;
    unsigned int *totals;
    int a32;
    unsigned int *storeArray;
    unsigned int *releaseArray;
} PaCo;

int PaCo_Release(PaCo *paco, void *x) __asm__("FUN_00024bb8");

int PaCo_ReleaseSamples(PaCo *paco, unsigned int *samples, void *x)
{
    register int ret __asm__ ("r9");
    unsigned int *src;
    unsigned int i;

    if (paco == NULL || samples == paco->releaseArray
        || (x != NULL ? paco->cb != NULL : paco->cb == NULL)) {
        ret = 2;
    } else {
        ret = 7;
        if (StarRec_PAL_MutexWait(paco->mutex) == 0) {
            src = samples != NULL ? samples : paco->releaseArray;
            for (i = 0; i < paco->channels; i++) {
                paco->totals[i] += src[i];
            }
            StarRec_PAL_memset(src, 0, paco->channels * 4);
            ret = PaCo_Release(paco, x);
            if (StarRec_PAL_MutexSignal(paco->mutex) != 0) {
                ret = 7;
            }
        }
    }
    return ret;
}

int PaCo_ReleaseSamplesForChannel(PaCo *paco, unsigned int amount, unsigned int channel, void *x)
{
    register int ret __asm__ ("r9");

    if (paco == NULL || amount == 0 || channel == 0 || channel > paco->channels) {
        ret = 2;
    } else if (x != NULL ? paco->cb != NULL : paco->cb == NULL) {
        ret = 2;
    } else {
        ret = 7;
        if (StarRec_PAL_MutexWait(paco->mutex) == 0) {
            paco->totals[channel - 1] += amount;
            ret = PaCo_Release(paco, x);
            if (StarRec_PAL_MutexSignal(paco->mutex) != 0) {
                ret = 7;
            }
        }
    }
    return ret;
}
