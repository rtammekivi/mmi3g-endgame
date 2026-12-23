#include "scp.h"

typedef struct PoolItem {
    int a[2];
    struct PoolItem *next;
} PoolItem;

typedef struct Pool {
    int a[14];
    StarRec_PAL_Mutex mutex;
    PoolItem *head;
} Pool;

PoolItem *sPool_PopTail(Pool *pool) __asm__("FUN_00038470");

PoolItem *sPool_PopTail(Pool *pool)
{
    PoolItem *last = NULL;
    PoolItem *prev;
    PoolItem *cur;

    if (pool == NULL || pool->mutex == NULL) {
        return NULL;
    }
    if (StarRec_PAL_MutexWait(pool->mutex) != 0) {
        return NULL;
    }
    if (pool->head != NULL) {
        last = prev = cur = pool->head;
        while (cur != NULL) {
            prev = last;
            last = cur;
            cur = cur->next;
        }
        if (last != pool->head) {
            prev->next = cur;
        } else {
            pool->head = cur;
        }
    }
    StarRec_PAL_MutexSignal(pool->mutex);
    return last;
}
