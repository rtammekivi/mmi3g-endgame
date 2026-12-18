/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AmxInChan_GetMode(struct AmxInChan *c, unsigned int *mode) __asm__("FUN_080f457c");

int AmxInChan_GetMode(struct AmxInChan *c, unsigned int *mode)
{
    int ret = 0;

    if (c == 0)
        ret = 1;
    else if (mode == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0)
        ret = 2;
    else {
        *mode = c->mode;
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
            ret = 2;
    }
    return ret;
}
