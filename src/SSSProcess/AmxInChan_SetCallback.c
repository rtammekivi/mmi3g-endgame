/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AmxInChan_SetCallback(struct AmxInChan *c, unsigned int off, AmxInFn fn, void *arg) __asm__("FUN_080f45d4");

int AmxInChan_SetCallback(struct AmxInChan *c, unsigned int off, AmxInFn fn, void *arg)
{
    int ret = 0;

    if (c == 0)
        ret = 1;
    else if (off > 1)
        ret = 1;
    else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0)
        ret = 2;
    else {
        if (off == 0) {
            if (fn == 0)
                ret = 1;
            c->fn = fn;
            c->arg = arg;
        } else {
            c->fn = 0;
            c->arg = 0;
        }
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
            ret = 2;
    }
    return ret;
}
