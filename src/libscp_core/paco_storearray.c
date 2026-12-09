#include "scp.h"

typedef struct PaCo {
    StarRec_PAL_Mutex mutex;
    int a4[8];
    void *storeArray;
    void *releaseArray;
} PaCo;

void *PaCo_GetStoreArray(PaCo *paco)
{
    void *ret = NULL;

    if (paco != NULL && StarRec_PAL_MutexWait(paco->mutex) == 0) {
        ret = paco->storeArray;
        if (StarRec_PAL_MutexSignal(paco->mutex) != 0) {
            ret = NULL;
        }
    }
    return ret;
}
