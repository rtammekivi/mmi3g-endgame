/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

struct SPMResultInfo {
    int f0[3];
    unsigned flags;
    int f16;
};

struct SPMResult {
    void *mutex;
    int f4[4];
    struct SPMResultInfo *info;
    int f24[6];
    int count;
    void *entries;
};

void *internStarRec_PAL_malloc(unsigned size);
int SPMResult_AllocEntries(struct SPMResult *result, int count) __asm__("FUN_08081f58");

int SPMResult_AllocEntries(struct SPMResult *result, int count)
{
    int ret;

    if (result == 0 || count <= 0) {
        ret = 0;
    } else if (StarRec_PAL_MutexWait(result->mutex) != 0) {
        ret = 0;
    } else {
        result->entries = internStarRec_PAL_malloc(count * 8);
        ret = 1;
        if (result->entries == 0)
            ret = 0;
        if (StarRec_PAL_MutexSignal(result->mutex) != 0)
            ret = 0;
    }
    return ret;
}
