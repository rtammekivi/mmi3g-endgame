#include "scp.h"

typedef struct LockedHandle {
    StarRec_PAL_Mutex mutex;
    int a[1];
    void *buf;
    int users;
} LockedHandle;

int sLocked_Free(LockedHandle **h) __asm__("FUN_000179c0");

int sLocked_Free(LockedHandle **h)
{
    int ret = 0;

    if (h == NULL) {
        ret = 1;
    } else if (*h == NULL) {
        ret = 1;
    } else if ((*h)->users != 0) {
        ret = 3;
    } else if (StarRec_PAL_MutexWait((*h)->mutex) != 0) {
        ret = 3;
    } else if (StarRec_PAL_MutexDeInit(&(*h)->mutex) != 0) {
        ret = 3;
    } else {
        internStarRec_PAL_free((*h)->buf);
        internStarRec_PAL_free(*h);
        *h = NULL;
    }
    return ret;
}
