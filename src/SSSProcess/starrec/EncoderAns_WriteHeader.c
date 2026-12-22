/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

static inline int WriteAnsHeader(struct EncoderAns *codec)
{
    unsigned int written = 0;
    int ret = 0;
    int size;
    void *header;

    if (codec->encoder == 0 || codec->output == 0)
        ret = 1;
    else if ((size = StarRec_ANS_Encoder_GetHeaderSize(codec->encoder)) == 0)
        ret = 8;
    else {
        header = internStarRec_PAL_calloc(size, 1);
        if (header == 0)
            ret = 3;
        else if (StarRec_IoWrite(codec->output, header, size, &written) != 0)
            ret = 8;
        else
            codec->headerWritten = 1;
        if (header != 0)
            internStarRec_PAL_free(header);
    }
    return ret;
}

int EncoderAns_WriteHeader(struct EncoderAns *codec)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->mutex == 0)
        ret = 1;
    else if (codec->threaded != 1)
        ret = 8;
    else if (StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 8;
    else {
        if (codec->state != CODEC_STARTED) {
            ret = 2;
            StarRec_PAL_MutexSignal(codec->mutex);
        } else {
            ret = WriteAnsHeader(codec);
            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                ret = 8;
        }
    }
    return ret;
}
