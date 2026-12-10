#include "scp.h"

typedef struct PoolItem {
    struct PoolItem *next;
    int a4;
    int a8;
    int a12;
} PoolItem;

typedef struct ItemPool {
    StarRec_PAL_Mutex mutex;
    int a4;
    PoolItem *items;
    PoolItem *a12;
    PoolItem *head;
} ItemPool;

int sItemPool_Init(ItemPool **pp, unsigned int size) __asm__("FUN_0001768c");

int sItemPool_Init(ItemPool **pp, unsigned int size)
{
    int ret = 0;
    ItemPool *m;
    unsigned int i;

    if (pp == NULL || *pp != NULL || size == 0) {
        ret = 1;
    } else {
        m = internStarRec_PAL_calloc(1, 20);
        *pp = m;
        if (m == NULL) {
            ret = 2;
        } else {
            m->items = internStarRec_PAL_calloc(size, 16);
            if ((*pp)->items == NULL) {
                ret = 2;
            } else {
                for (i = 1; i < size; i++) {
                    (*pp)->items[i - 1].next = &(*pp)->items[i];
                }
                (*pp)->a4 = 0;
                (*pp)->items[size - 1].next = NULL;
                (*pp)->head = (*pp)->items;
                (*pp)->a12 = NULL;
                if (StarRec_PAL_MutexInit(&(*pp)->mutex) != 0) {
                    ret = 3;
                }
            }
        }
        if (ret != 0) {
            if (*pp != NULL) {
                if ((*pp)->mutex != NULL) {
                    StarRec_PAL_MutexDeInit(&(*pp)->mutex);
                }
                if ((*pp)->items != NULL) {
                    internStarRec_PAL_free((*pp)->items);
                }
                internStarRec_PAL_free(*pp);
                *pp = NULL;
            }
        }
    }
    return ret;
}
