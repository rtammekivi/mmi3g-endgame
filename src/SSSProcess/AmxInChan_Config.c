/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int FUN_080f42d8(struct AmxInChan *c, int a, int b, int d, int e, int f);

int AmxInChan_Config(struct AmxInChan *c, int a, int b, int d, int e, int f) __asm__("FUN_080f4360");

int AmxInChan_Config(struct AmxInChan *c, int a, int b, int d, int e, int f)
{
    int ret = 1;

    if (c != 0 && c->matrix != 0) {
        ret = 2;
        if (StarRec_PAL_MutexWait(c->matrix->mutex) == 0) {
            ret = FUN_080f42d8(c, a, b, d, e, f);
            if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
                ret = 2;
        }
    }
    return ret;
}
