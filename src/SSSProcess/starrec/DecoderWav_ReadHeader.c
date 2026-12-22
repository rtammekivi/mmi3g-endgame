/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int DecoderWav_ReadHeader(struct DecoderWav *codec)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 10;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 10;
    else {
        if (codec->state != CODEC_STARTED)
            ret = 2;
        else if (codec->header == 0)
            ret = 10;
        else
            codec->readHeader = 1;
        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
            ret = 10;
    }
    return ret;
}
