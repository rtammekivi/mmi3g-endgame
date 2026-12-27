/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

static inline int MelBank_FreeData(struct MelBank *bank)
{
    int ret = 0;

    if (bank == 0)
        ret = 1;
    if (ret == 0) {
        if (bank->owned != 0) {
            internStarRec_PAL_free(bank->data);
            bank->data = 0;
        }
    }
    return ret;
}

void MelBank_Free(struct MelBank **handle)
{
    struct MelBank *bank;

    if (*handle != 0) {
        bank = *handle;
        MelBank_FreeData(bank);
        internStarRec_PAL_free(bank);
    }
    *handle = 0;
}
