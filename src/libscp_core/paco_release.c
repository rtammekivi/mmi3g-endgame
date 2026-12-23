#include "scp.h"

typedef struct PaCoSlot {
    void *pkg;
    unsigned int *samples;
    int state;
} PaCoSlot;

typedef struct PaCo {
    StarRec_PAL_Mutex mutex;
    void *cb;
    void *cbArg;
    unsigned int count;
    unsigned int channels;
    unsigned int head;
    unsigned int tail;
    unsigned int *totals;
    unsigned int *pending;
    unsigned int *storeArray;
    unsigned int *releaseArray;
    PaCoSlot *slots;
} PaCo;

int PaCo_Next(PaCo *paco, unsigned int *index) __asm__("FUN_00024ad0");
int sPaCo_Drain(PaCo *p, void **out) __asm__("FUN_00024b04");
int PaCo_Release(PaCo *p, void *x) __asm__("FUN_00024bb8");

int PaCo_Release(PaCo *p, void *x)
{
    int ret = 0;
    unsigned int idx = 0;
    unsigned int i;
    unsigned int released;
    unsigned int need;
    unsigned int left;
    unsigned int *totals;

    if (p == NULL || (x != NULL ? p->cb != NULL : p->cb == NULL)) {
        ret = 2;
    } else if (p->slots[p->tail].state == 0) {
        ret = 6;
    } else {
        idx = p->tail;
        totals = p->totals;
        do {
            released = 0;
            need = 0;
            left = 0;
            if (p->slots[idx].state == 0) {
                ret = 6;
            } else {
                for (i = 0; i < p->channels; i++) {
                    if (totals[i] < p->slots[idx].samples[i]) {
                        p->pending[i] -= totals[i];
                        released += totals[i];
                        p->slots[idx].samples[i] -= totals[i];
                        totals[i] = 0;
                        need += p->slots[idx].samples[i];
                    } else {
                        p->pending[i] -= p->slots[idx].samples[i];
                        released += p->slots[idx].samples[i];
                        totals[i] -= p->slots[idx].samples[i];
                        p->slots[idx].samples[i] = 0;
                        left += totals[i];
                    }
                }
                if (idx == p->tail && need == 0) {
                    ret = sPaCo_Drain(p, x);
                    idx = p->tail;
                } else {
                    PaCo_Next(p, &idx);
                }
                if (released == 0) {
                    for (i = 0; ret == 0 && i < p->channels; i++) {
                        if (totals[i] != 0 && p->pending[i] == 0) {
                            ret = 6;
                        }
                    }
                }
                if (p->cb == NULL && ret == 0) {
                    if (left != 0 || p->slots[p->tail].state == 2) {
                        ret = 1;
                    }
                }
            }
        } while (left != 0 && ret == 0);
    }
    return ret;
}
