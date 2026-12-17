/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AmxExOutChan_SetMode(struct AmxExOutChan *n, unsigned int mode) __asm__("FUN_080f6228");

int AmxExOutChan_SetMode(struct AmxExOutChan *n, unsigned int mode)
{
    int ret = 0;

    if (n == 0)
        ret = 1;
    else if (mode > 1)
        ret = 1;
    else if (StarRec_PAL_MutexWait(n->matrix->mutex) != 0)
        ret = 2;
    else {
        n->mode = mode;
        if (StarRec_PAL_MutexSignal(n->matrix->mutex) != 0)
            ret = 2;
    }
    return ret;
}
