#include "scp.h"

extern void *sharedLock __asm__("d_00059c50") __attribute__((visibility("hidden")));

int sSharedLock_Init(void) __asm__("FUN_00021324");

int sSharedLock_Init(void)
{
    int ret = 0;
    void *old = sharedLock;

    if (old != NULL) {
        ret = 2;
    } else {
        sharedLock = internStarRec_PAL_calloc(1, 8);
        if (sharedLock == NULL) {
            ret = 4;
        } else {
            if (StarRec_PAL_MutexInit(sharedLock) != 0) {
                ret = 3;
            }
            if (ret != 0) {
                internStarRec_PAL_free(sharedLock);
                sharedLock = old;
            }
        }
    }
    return ret;
}
