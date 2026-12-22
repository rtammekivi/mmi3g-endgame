/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int DecoderAns_Start(struct DecoderAns *codec, void *output, void *callback, void *callbackArg)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (output == 0)
        ret = 1;
    else if (callback == 0)
        ret = 1;
    else if (callbackArg == 0)
        ret = 1;
    else if (codec->mutex == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 10;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 10;
    else {
        if (codec->state != CODEC_IDLE) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            codec->output = output;
            codec->callback = callback;
            codec->callbackArg = callbackArg;
            codec->state = CODEC_STARTED;
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 10;
        }
    }
    return ret;
}
