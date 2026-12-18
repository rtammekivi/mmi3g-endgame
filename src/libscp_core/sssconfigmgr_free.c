#include "scp.h"

typedef struct FrCfg {
    void *cfg;
    char *name;
    int refs;
    int a12;
    struct FrCfg *next;
} FrCfg;

typedef struct FrShared {
    StarRec_PAL_Mutex mutex;
    FrCfg *list;
} FrShared;

extern FrShared *sharedLock __asm__("d_00059c50") __attribute__((visibility("hidden")));

int ConfigMgr_DeInit(void **c);

static __inline__ int sSharedLock_DeInit(void)
{
    int ret = 0;

    if (sharedLock == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexDeInit(&sharedLock->mutex) != 0) {
        ret = 3;
    } else {
        internStarRec_PAL_free(sharedLock);
        sharedLock = NULL;
    }
    return ret;
}

int SSSConfigMgr_Free(void **pp)
{
    int ret = 9;
    FrCfg *cur;
    FrCfg *prev;

    if (pp == NULL) {
        return 2;
    }
    if (*pp == NULL) {
        return 2;
    }
    if (sharedLock == NULL || StarRec_PAL_MutexWait(sharedLock->mutex) != 0) {
        ret = 3;
    } else {
        cur = sharedLock->list;
        prev = cur;
        while (cur != NULL && ret == 9) {
            if (*pp == cur->cfg) {
                ret = 0;
                if (--cur->refs == 0) {
                    ret = ConfigMgr_DeInit(&cur->cfg);
                    if (ret == 0) {
                        if (prev == cur) {
                            sharedLock->list = cur->next;
                        } else {
                            prev->next = cur->next;
                        }
                        internStarRec_PAL_free(cur->name);
                        internStarRec_PAL_free(cur);
                        cur = NULL;
                    }
                }
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (StarRec_PAL_MutexSignal(sharedLock->mutex) != 0) {
            ret = 3;
        }
        if (sharedLock->list == NULL) {
            ret = sSharedLock_DeInit();
        }
        if (ret == 0) {
            *pp = NULL;
        }
    }
    return ret;
}
