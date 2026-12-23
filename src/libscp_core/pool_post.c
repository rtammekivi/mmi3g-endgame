#include "scp.h"

typedef struct PoolItem {
    int kind;
    void *data;
    struct PoolItem *next;
} PoolItem;

typedef struct Pool {
    int a[5];
    StarRec_PAL_Sema sema;
} Pool;

typedef struct PoolOwner {
    int a[4];
    Pool *pool;
} PoolOwner;

int sPool_Push(Pool *pool, PoolItem *item) __asm__("FUN_000384e4");
int sPool_Post(PoolOwner *o, void *data) __asm__("FUN_00038cb4");

int sPool_Post(PoolOwner *o, void *data)
{
    int ret = 0;
    Pool *pool;
    PoolItem *item;

    if (o == NULL || (pool = o->pool) == NULL || pool->sema == NULL) {
        ret = 2;
    } else {
        item = internStarRec_PAL_calloc(1, 12);
        if (item == NULL) {
            ret = 3;
        } else {
            item->kind = 0;
            item->data = data;
            item->next = NULL;
            sPool_Push(pool, item);
            __asm__ ("");
            if (StarRec_PAL_SemaSignal(pool->sema) != 0) {
                return 4;
            }
        }
    }
    return ret;
}
