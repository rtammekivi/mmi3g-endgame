/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int StarRec_PAL_SemaWait(void *sema);
void *memset(void *p, int c, unsigned int size);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
int StarRec_IoRead(void *io, void *data, unsigned int size, unsigned int *got);
int StarRec_SRC_Write_open(void **src, struct CodecRates *rates);
int StarRec_SRC_Write_close(void **src);
int StarRec_SRC_Write_process(void *src, const short *samples, unsigned int count, unsigned int *produced);
int StarRec_SRC_Write_getData(void *src, short *samples, unsigned int count, unsigned int *frames);
int StarRec_ANS_Decoder_Init(void **decoder);
int StarRec_ANS_Decoder_DeInit(void **decoder);
int StarRec_ANS_Decoder_Reset(void *decoder);
unsigned int StarRec_ANS_Decoder_GetMaxInputDataBlockSize(void *decoder);
int StarRec_ANS_Decoder_Decode(void *decoder, const void *packet, unsigned int size, short **samples, unsigned int *count);
int DecoderANS_FireCallback(struct DecoderAns *codec, void **msg, int event) __asm__("FUN_080a1088");
void *DecoderAns_Thread(void *arg) __asm__("FUN_080a11c0");

void *DecoderAns_Thread(void *arg)
{
    int ret = 0;
    int last = 0;
    struct DecoderAns *codec = 0;
    void *msg = 0;
    short *samples = 0;
    void *data = 0;
    unsigned int got = 0;
    unsigned int written = 0;
    unsigned int frames = 0;
    unsigned int count = 0;
    unsigned int produced;
    int opened;
    char *packet;
    short *out = 0;
    unsigned int fill = 0;
    unsigned int offset = 0;
    unsigned int pos = 0;
    int flush = 0;
    int phase;
    unsigned int block;
    short silence[7];

    opened = 0;
    phase = 0;
    memset(silence, 0, sizeof(silence));
    codec = arg;
    if (codec == 0) {
        ret = 1;
    } else if (codec->started == 0) {
        ret = 1;
    } else if (codec->f28 != 0) {
        ret = 1;
    } else if (codec->queue == 0) {
        ret = 1;
    } else if (codec->mutex == 0) {
        ret = 1;
    } else {
        codec->threaded = 1;
        if (StarRec_ANS_Decoder_Init((void **)&codec->f28) != 0) {
            ret = 10;
        } else {
            block = StarRec_ANS_Decoder_GetMaxInputDataBlockSize((void *)codec->f28);
            packet = internStarRec_PAL_calloc(block, 1);
            if (packet == 0) {
                ret = 5;
            } else if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
                ret = 10;
            } else {
                opened = 1;
                if (StarRec_PAL_SemaSignal(codec->started) != 0)
                    ret = 10;
            }
            while (codec->state != 5 && phase != 6 && ret == 0) {
                if (codec->state == 4) {
                    last = 0;
                    flush = 1;
                    phase = 5;
                    if (data != 0)
                        DecoderANS_FireCallback(codec, &data, 3);
                    else if (msg != 0)
                        DecoderANS_FireCallback(codec, &msg, 3);
                }
                switch (phase) {
                case 0:
                    if (MsgQueue_ReceiveMsg(codec->queue, &msg) != 0) {
                        ret = 10;
                    } else if (codec->state == 0) {
                        ret = 10;
                    } else if (codec->state == 5) {
                        phase = 6;
                    } else if (codec->state == 4) {
                        last = 0;
                        flush = 1;
                        phase = 5;
                    } else if (msg == 0) {
                        if (codec->state == 3)
                            phase = 4;
                    } else {
                        data = msg;
                        msg = 0;
                        phase = 1;
                    }
                    break;
                case 1:
                    if (data == 0) {
                        ret = 10;
                    } else if (packet == 0) {
                        ret = 10;
                    } else {
                        int err = 0;

                        got = 0;
                        err = StarRec_IoRead(data, packet + fill, block - fill, &got);
                        switch (err) {
                        case 0:
                            fill += got;
                            if (block == fill) {
                                fill = 0;
                                phase = 2;
                            }
                            break;
                        case 5:
                            if (DecoderANS_FireCallback(codec, &data, 0) != 0)
                                ret = 10;
                            else
                                phase = 0;
                            break;
                        default:
                            if (DecoderANS_FireCallback(codec, &data, 5) != 0) {
                                ret = 10;
                            } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                ret = 10;
                            } else {
                                codec->state = 4;
                                if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                    ret = 10;
                            }
                            break;
                        }
                    }
                    break;
                case 2: {
                    unsigned int size = block;

                    if (fill != 0)
                        size = fill;
                    samples = 0;
                    count = 0;
                    if (StarRec_ANS_Decoder_Decode((void *)codec->f28, packet, size, &samples, &count) != 0) {
                        ret = 10;
                    } else if (count != 0) {
                        phase = 3;
                    } else if (last == 1) {
                        if (codec->rates->input != codec->rates->output) {
                            phase = 4;
                            fill = 0;
                        } else {
                            phase = 5;
                            flush = 0;
                        }
                    } else {
                        phase = 1;
                    }
                    break;
                }
                case 3: {
                    int err = 0;
                    int convert = 1;

                    written = 0;
                    if (codec->rates->input != codec->rates->output) {
                        if (flush == 1) {
                            samples = silence;
                            count = 7;
                        }
                    } else {
                        out = samples;
                        frames = count;
                        convert = 0;
                        pos = frames;
                    }
                    if (codec->output == 0) {
                        ret = 10;
                    } else if (samples == 0) {
                        ret = 10;
                    } else if (offset & 1) {
                        ret = 10;
                    } else {
                        produced = 0;
                        if ((frames == 0 && convert) != 0) {
                            unsigned int n;

                            if (flush == 1)
                                n = count;
                            else
                            {
                                n = 256;
                                if (count - pos < 256)
                                    n = count - pos;
                            }
                            if (StarRec_SRC_Write_process(codec->src, samples + pos, n, &produced) != 0) {
                                ret = 10;
                            } else {
                                pos += n;
                                if (pos > count) {
                                    ret = 10;
                                } else if (StarRec_SRC_Write_getData(codec->src, codec->buffer, produced, &frames) != 0) {
                                    ret = 10;
                                } else if (frames == 0) {
                                    phase = 1;
                                    out = 0;
                                    offset = 0;
                                    pos = 0;
                                } else {
                                    out = codec->buffer;
                                }
                            }
                        }
                        if (ret == 0 && out != 0) {
                            err = StarRec_IoWrite(codec->output, out + offset / 2, frames * 2 - offset, &written);
                            switch (err) {
                            case 0:
                                offset += written;
                                if (frames * 2 == offset) {
                                    if (pos == count) {
                                        if (flush == 1) {
                                            phase = 5;
                                            flush = 0;
                                        } else if (last == 1) {
                                            if (codec->rates->input == codec->rates->output) {
                                                phase = 5;
                                                flush = 0;
                                            } else {
                                                flush = 1;
                                            }
                                        } else {
                                            phase = 1;
                                        }
                                        pos = 0;
                                    }
                                    offset = 0;
                                    frames = 0;
                                }
                                break;
                            case 5:
                                if (DecoderANS_FireCallback(codec, &codec->output, 1) != 0)
                                    ret = 10;
                                else if (StarRec_PAL_SemaWait(codec->sema) != 0)
                                    ret = 10;
                                else if (codec->output == 0)
                                    phase = 0;
                                break;
                            default:
                                if (DecoderANS_FireCallback(codec, &data, 5) != 0) {
                                    ret = 10;
                                } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                    ret = 10;
                                } else {
                                    codec->state = 4;
                                    if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                        ret = 10;
                                }
                                break;
                            }
                        }
                    }
                    break;
                }
                case 4:
                    if (fill != 0) {
                        phase = 2;
                    } else {
                        phase = 3;
                        flush = 1;
                        if (codec->rates->input == codec->rates->output) {
                            phase = 5;
                            flush = 0;
                        }
                    }
                    last = 1;
                    break;
                case 5:
                    if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                        ret = 10;
                    } else if (StarRec_ANS_Decoder_Reset((void *)codec->f28) != 0 || DecoderAns_Close(codec) != 0) {
                        StarRec_PAL_MutexSignal(codec->mutex);
                        ret = 10;
                    } else {
                        offset = 0;
                        fill = 0;
                        last = 0;
                        phase = 0;
                        pos = 0;
                        frames = 0;
                        if (flush == 1) {
                            unsigned int flushed = 0;
                            unsigned int left = 0;

                            if (StarRec_SRC_Write_process(codec->src, silence, 0, &flushed) != 0)
                                ret = 10;
                            else if (StarRec_SRC_Write_getData(codec->src, codec->buffer, flushed, &left) != 0)
                                ret = 10;
                            flush = 0;
                        }
                        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                            ret = 10;
                    }
                    break;
                default:
                    ret = 10;
                    break;
                }
            }
            if (StarRec_ANS_Decoder_DeInit((void **)&codec->f28) != 0)
                ret = 10;
            else
                codec->f28 = 0;
            if (packet != 0)
                internStarRec_PAL_free(packet);
            if (opened == 1) {
                if (StarRec_SRC_Write_close(&codec->src) != 0)
                    ret = 10;
            }
        }
    }
    if (codec != 0) {
        codec->threaded = 0;
        if (ret != 0) {
            if (msg != 0)
                DecoderANS_FireCallback(codec, &msg, 5);
            else
                DecoderANS_FireCallback(codec, 0, 5);
        }
    }
    return 0;
}
