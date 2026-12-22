/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int DecoderAns_Finish(struct DecoderAns *codec)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->mutex == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 10;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 10;
    else {
        if (codec->state != CODEC_RUNNING) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            codec->state = CODEC_FINISHING;
            if (MsgQueue_SendMsg(codec->queue, 0, 0) != 0)
                ret = 10;
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 10;
        }
    }
    return ret;
}
