/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int EncoderAns_Abort(struct EncoderAns *codec)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->queue == 0)
        ret = 1;
    else if (codec->mutex == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 8;
    else {
        if (codec->state == CODEC_IDLE)
            ret = 2;
        else {
            codec->state = CODEC_ABORTED;
            if (codec->threaded == 1) {
                if (MsgQueue_SendMsg(codec->queue, 0, 0) != 0)
                    ret = 8;
                codec->outputSet = 0;
            } else
                ret = EncoderAns_Close(codec);
        }
        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
            ret = 8;
    }
    return ret;
}
