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
    int a16;
    unsigned int head;
    unsigned int tail;
    int a28[4];
    PaCoSlot *slots;
} PaCo;

int PaCo_Next(PaCo *paco, unsigned int *index) __asm__("FUN_00024ad0");

int PaCo_StoreInfoPackage(PaCo *paco, void *pkg)
{
    int ret = 0;

    if (paco == NULL || pkg == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(paco->mutex) != 0) {
        ret = 7;
    } else {
        if (paco->slots[paco->head].state != 0) {
            ret = 5;
        } else if (paco->cb != NULL && paco->tail == paco->head) {
            paco->cb(pkg, paco->cbArg);
        } else {
            paco->slots[paco->head].pkg = pkg;
            paco->slots[paco->head].state = 2;
            PaCo_Next(paco, &paco->head);
        }
        if (StarRec_PAL_MutexSignal(paco->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
