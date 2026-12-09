#include "scp.h"

typedef struct MemHdr {
    int size;
    int refs;
} MemHdr;

typedef struct MemPool {
    int a[2];
    StarRec_PAL_Mutex mutex;
    int a12[3];
    void *mem;
} MemPool;

typedef struct MemOwner {
    int a[6];
    MemPool *pool;
} MemOwner;

int sMemMgr_Release(MemOwner *o, char *data) __asm__("FUN_00009288");

int sMemMgr_Release(MemOwner *o, char *data)
{
    int ret = 0;
    MemHdr *hdr = NULL;
    MemPool *pool;

    if (o == NULL) {
        ret = 2;
    } else if (data == NULL) {
        ret = 2;
    } else if ((pool = o->pool) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(pool->mutex) != 0) {
        ret = 12;
    } else {
        hdr = (MemHdr *)(data - 8);
        if (hdr->refs != 0) {
            hdr->refs--;
        }
        if (hdr->refs == 0) {
            MemMgr_Free__(pool->mem, &hdr);
        }
        if (StarRec_PAL_MutexSignal(pool->mutex) != 0) {
            ret = 12;
        }
    }
    return ret;
}
