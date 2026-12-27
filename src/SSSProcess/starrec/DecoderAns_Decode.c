/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int StarRec_ANS_Decoder_GetHeaderSize(int decoder);
int StarRec_ANS_Decoder_ReadHeader(int decoder, const char *header);
int StarRec_IoRead(void *io, void *data, int size, int *read);
int StarRec_SRC_Write_open(void **converter, struct CodecRates *rates);
int StarRec_SRC_Write_close(void **converter);
int DecoderAns_Decode(struct DecoderAns *codec, void *data) __asm__("FUN_080a1954");

static inline void SetRate(struct DecoderAns *codec, struct CodecRates *rates, int old, int rate, int *ret)
{
    if (old != rate) {
        rates->input = rate;
        if (StarRec_SRC_Write_close(&codec->src) == 0) {
            if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
                *ret = 10;
                codec->rates->input = old;
                StarRec_SRC_Write_open(&codec->src, codec->rates);
            }
        } else {
            *ret = 10;
        }
    }
}

static inline int SendData(void *queue, void **data)
{
    return MsgQueue_TrySendMsg(queue, *data, 0);
}

static inline int DecoderAns_CheckHeader(struct DecoderAns *codec, void *io)
{
    int ret = 0;
    int read = 0;
    int size;
    char *header;
    int old;
    struct CodecRates *rates;

    if (codec == 0) {
        ret = 1;
    } else if (io == 0) {
        ret = 1;
    } else if (codec->f28 == 0) {
        ret = 1;
    } else {
        size = StarRec_ANS_Decoder_GetHeaderSize(codec->f28);
        if (size == 0) {
            ret = 10;
        } else {
            header = internStarRec_PAL_calloc(1, size);
            if (codec == 0) {
                ret = 5;
            } else {
                if (StarRec_IoRead(io, header, size, &read) == 0 && size == read
                    && StarRec_ANS_Decoder_ReadHeader(codec->f28, header) == 0) {
                    rates = codec->rates;
                    old = rates->input;
                    switch (header[3]) {
                    case 0:
                        SetRate(codec, rates, old, 22050, &ret);
                        break;
                    case '1':
                        SetRate(codec, rates, old, 8000, &ret);
                        break;
                    case '2':
                        SetRate(codec, rates, old, 11025, &ret);
                        break;
                    case '3':
                        SetRate(codec, rates, old, 44100, &ret);
                        break;
                    default:
                        ret = 10;
                        break;
                    }
                } else {
                    ret = 10;
                }
                if (header != 0)
                    internStarRec_PAL_free(header);
            }
        }
    }
    return ret;
}

int DecoderAns_Decode(struct DecoderAns *codec, void *data)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (data == 0)
        ret = 1;
    else if (codec->mutex == 0)
        ret = 1;
    else if (codec->queue == 0)
        ret = 1;
    else if (codec->threaded != 1 || StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 10;
    else if (codec->state == CODEC_ABORTED) {
        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
            ret = 10;
        else
            ret = 9;
    } else if (codec->state != CODEC_STARTED && codec->state != CODEC_RUNNING) {
        ret = 2;
        StarRec_PAL_MutexSignal(codec->mutex);
    } else {
        if (codec->state == CODEC_STARTED) {
            if (codec->readHeader == 1 && DecoderAns_CheckHeader(codec, data) == 0)
                codec->readHeader = 0;
            else
                ret = 10;
        }
        if (ret == 0) {
            switch (SendData(codec->queue, &data)) {
            case 0:
                if (codec->state != CODEC_RUNNING)
                    codec->state = CODEC_RUNNING;
                break;
            case 4:
                ret = 10;
                break;
            default:
                ret = 10;
                break;
            }
        }
        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
            ret = 10;
    }
    return ret;
}
