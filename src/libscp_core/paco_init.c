#include "scp.h"

typedef struct PaCoSlot {
    int a0;
    int *buf;
    int used;
} PaCoSlot;

typedef struct PaCo {
    StarRec_PAL_Mutex mutex;
    void *cb;
    void *arg;
    unsigned int count;
    unsigned int size;
    int a20;
    int a24;
    int *storeArray;
    int *releaseArray;
    int *a36;
    int *a40;
    PaCoSlot *slots;
} PaCo;

int PaCo_DeInit(PaCo **pp, int force);

int PaCo_Init(PaCo **pp, unsigned int count, unsigned int size, void *cb, void *arg)
{
    int ret = 0;
    PaCo *p = NULL;
    int *buf;
    unsigned int i;

    if (pp == NULL || *pp != NULL || count == 0 || size == 0) {
        ret = 2;
    } else if ((p = internStarRec_PAL_calloc(1, 48)) == NULL) {
        ret = 3;
    } else if (StarRec_PAL_MutexInit(&p->mutex) != 0) {
        ret = 7;
    } else {
        p->slots = internStarRec_PAL_calloc(count, 12);
        if (p->slots == NULL || (buf = internStarRec_PAL_calloc((count + 4) * size, 4)) == NULL) {
            ret = 3;
        } else {
            for (i = 0; i < count; i++) {
                p->slots[i].buf = buf + i * size;
                p->slots[i].used = 0;
            }
            p->count = count;
            p->size = size;
            p->storeArray = buf + i * size;
            i++;
            *pp = p;
            p->releaseArray = buf + i * size;
            i++;
            p->a36 = buf + i * size;
            i++;
            p->a40 = buf + i * size;
            p->cb = cb;
            p->arg = arg;
            p->a20 = 0;
            p->a24 = 0;
            p = NULL;
        }
        if (p != NULL) {
            PaCo_DeInit(&p, 0);
        }
    }
    return ret;
}
