/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int FUN_080f3c60(struct AmxMatrix *m, const char *in, const char *out, int gain);

int AudioMatrix_SetMatrixNodeByName(struct AmxMatrix *m, const char *in, const char *out, int gain) __asm__("FUN_080f7744");

int AudioMatrix_SetMatrixNodeByName(struct AmxMatrix *m, const char *in, const char *out, int gain)
{
    int ret = 1;

    if (m != 0) {
        ret = 2;
        if (StarRec_PAL_MutexWait(m->mutex) == 0) {
            ret = FUN_080f3c60(m, in, out, gain);
            if (StarRec_PAL_MutexSignal(m->mutex) != 0)
                ret = 2;
        }
    }
    return ret;
}
