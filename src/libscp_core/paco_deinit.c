#include "scp.h"

typedef struct PaCoSlot {
    void *pkg;
    void *samples;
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
int PaCo_DeInit(PaCo **paco, void **out);

int PaCo_DeInit(PaCo **paco, void **out)
{
    int ret = 0;

    if (paco == NULL || *paco == NULL || (out != NULL ? (*paco)->cb != NULL : (*paco)->cb == NULL)) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait((*paco)->mutex) != 0) {
        ret = 7;
    } else {
        if ((*paco)->slots != NULL) {
            if ((*paco)->slots->samples != NULL) {
                if ((*paco)->slots[(*paco)->tail].state != 0) {
                    do {
                        if ((*paco)->cb != NULL) {
                            (*paco)->cb((*paco)->slots[(*paco)->tail].pkg, (*paco)->cbArg);
                        } else if (out != NULL) {
                            ret = 1;
                            *out = (*paco)->slots[(*paco)->tail].pkg;
                        }
                        (*paco)->slots[(*paco)->tail].pkg = NULL;
                        (*paco)->slots[(*paco)->tail].state = 0;
                        PaCo_Next(*paco, &(*paco)->tail);
                    } while ((*paco)->slots[(*paco)->tail].state != 0 && (*paco)->cb != NULL);
                }
                if (ret != 1) {
                    internStarRec_PAL_free((*paco)->slots->samples);
                    (*paco)->slots->samples = NULL;
                }
            }
            if (ret != 1) {
                internStarRec_PAL_free((*paco)->slots);
                (*paco)->slots = NULL;
            }
        }
        if (ret != 1) {
            if (StarRec_PAL_MutexDeInit(&(*paco)->mutex) != 0) {
                ret = 7;
            }
        }
        if (ret != 1) {
            internStarRec_PAL_free(*paco);
            *paco = NULL;
        } else if (StarRec_PAL_MutexSignal((*paco)->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
