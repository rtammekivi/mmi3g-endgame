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

int sPool_Push(Pool *pool, PoolItem *item) __asm__("FUN_000384e4");

int sPool_Push(Pool *pool, PoolItem *item)
{
    if (pool == NULL) {
    } else if (pool->mutex == NULL || item == NULL) {
    } else if (StarRec_PAL_MutexWait(pool->mutex) == 0) {
        PoolItem *head = pool->head;

        pool->head = item;
        item->next = head;
        StarRec_PAL_MutexSignal(pool->mutex);
    }
}
