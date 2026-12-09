#include "scp.h"

typedef struct AllocPool {
    int a[2];
    StarRec_PAL_Mutex mutex;
    int a12[3];
    void *mem;
    int a28;
    char *msg;
    int a36;
    void *target;
    int a44[4];
    void (*cb)(void *arg, void *msg);
    void *cbarg;
} AllocPool;

typedef struct AllocOwner {
    int a[6];
    AllocPool *pool;
} AllocOwner;

typedef struct AllocHdr {
    int size;
    int refs;
} AllocHdr;

int sNotify_One(AllocOwner *o, void *t, char *msg) __asm__("FUN_00009310");
int sMemMgr_Alloc(AllocOwner *o, unsigned int size, char **out) __asm__("FUN_000093c0");

int sMemMgr_Alloc(AllocOwner *o, unsigned int size, char **out)
{
    int ret = 0;
    AllocPool *pool;
    AllocHdr *hdr;
    char *data;

    if (o == NULL) {
        ret = 2;
    } else if (size == 0) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if ((pool = o->pool) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(pool->mutex) != 0) {
        ret = 12;
    } else {
        hdr = MemMgr_Malloc(pool->mem, size + 9, NULL);
        if (hdr == NULL) {
            if (pool->cb != NULL) {
                pool->cb(pool->cbarg, pool->msg);
            }
            if (pool->target != NULL) {
                sNotify_One(o, pool->target, pool->msg);
            }
            ret = 5;
        } else {
            hdr->size = 0;
            hdr->refs = 1;
            data = (char *)hdr + 8;
            *out = data;
            data[size] = 0;
        }
        if (StarRec_PAL_MutexSignal(pool->mutex) != 0) {
            ret = 12;
        }
    }
    return ret;
}
