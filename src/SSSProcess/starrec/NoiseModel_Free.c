/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void NoiseModel_Free(struct NoiseModel **handle, void **extra)
{
    struct NoiseModel *model = handle != 0 ? *handle : 0;

    if (model != 0) {
        SIG_FREE(model->mean);
        SIG_FREE(model->sum);
        SIG_FREE(*handle);
    }
    if (extra != 0)
        SIG_FREE(*extra);
}
