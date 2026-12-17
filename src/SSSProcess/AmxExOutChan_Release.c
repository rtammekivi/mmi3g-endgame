/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int FUN_080f320c(struct AmxMatrix *m, char *body);

int AmxExOutChan_Release(struct AmxExOutChan *n, char *body) __asm__("FUN_080f61c4");

int AmxExOutChan_Release(struct AmxExOutChan *n, char *body)
{
    int ret = 0;

    if (n == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(n->matrix->mutex) != 0)
        ret = 2;
    else {
        if (FUN_080f320c(n->matrix, body) != 0)
            ret = 1;
        if (StarRec_PAL_MutexSignal(n->matrix->mutex) != 0)
            ret = 2;
    }
    return ret;
}
