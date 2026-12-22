/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void Decoder_Free(struct Decoder **handle)
{
    struct Decoder *decoder = *handle;

    if (decoder != 0) {
        SIG_FREE(decoder->f292);
        SIG_FREE(decoder->f296);
        SIG_FREE(decoder->f220);
        SIG_FREE(decoder->f256);
        SIG_FREE(decoder->f232);
        SIG_FREE(*handle);
    }
}
