/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct RpsWork {
    void *f0;
    void *f4;
    void *f8;
    int f12[6];
    void *f36;
    void *f40;
    void *f44;
};

struct RpsState {
    int f0[3];
    void *f12;
    void *f16;
    void *f20;
    struct RpsWork *work;
};

void RpsState_Free(struct RpsState **handle, void ***extra) __asm__("FUN_0810e440");

void RpsState_Free(struct RpsState **handle, void ***extra)
{
    if (handle != 0 && *handle != 0) {
        if ((*handle)->work != 0) {
            SIG_FREE((*handle)->work->f0);
            SIG_FREE((*handle)->work->f8);
            SIG_FREE((*handle)->work->f4);
            SIG_FREE((*handle)->work->f36);
            SIG_FREE((*handle)->work->f44);
            SIG_FREE((*handle)->work->f40);
            SIG_FREE((*handle)->work);
        }
        SIG_FREE((*handle)->f20);
        SIG_FREE((*handle)->f16);
        SIG_FREE((*handle)->f12);
        SIG_FREE(*handle);
    }
    if (extra != 0 && *extra != 0) {
        SIG_FREE(**extra);
        SIG_FREE(*extra);
    }
}
