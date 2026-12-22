/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void FftWork_Free(struct FftWork **handle, void ***buffer)
{
    if (buffer != 0 && *buffer != 0) {
        internStarRec_PAL_free(**buffer);
        internStarRec_PAL_free(*buffer);
        *buffer = 0;
    }
    if (handle != 0 && *handle != 0) {
        StarRec_PAL_FFTDeInit_Float((*handle)->fft);
        internStarRec_PAL_free((*handle)->f24);
        internStarRec_PAL_free((*handle)->f28);
        internStarRec_PAL_free(*handle);
        *handle = 0;
    }
}
