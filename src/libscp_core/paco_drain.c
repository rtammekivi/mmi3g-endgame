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

int sPaCo_Drain(PaCo *p, void **out) __asm__("FUN_00024b04");

int sPaCo_Drain(PaCo *p, void **out)
{
    int ret = 0;

    if (p == NULL || (out != NULL ? p->cb != NULL : p->cb == NULL)) {
        ret = 2;
    } else {
        do {
            if (p->cb != NULL) {
                p->cb(p->slots[p->tail].pkg, p->cbArg);
            } else if (out != NULL) {
                *out = p->slots[p->tail].pkg;
            }
            p->slots[p->tail].pkg = NULL;
            p->slots[p->tail].state = 0;
            PaCo_Next(p, &p->tail);
        } while (p->slots[p->tail].state == 2 && p->cb != NULL);
    }
    return ret;
}
