/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int StarRec_PAL_SemaWait(void *sema);
void *StarRec_PAL_memset(void *p, int c, unsigned int size);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
int StarRec_IoRead(void *io, void *data, unsigned int size, unsigned int *got);
int StarRec_IoSeek(void *io, int offset, int whence);
int StarRec_SRC_getInfo(void *src, int what, unsigned int *out);
int StarRec_SRC_Read_open(void **src, struct CodecRates *rates);
int StarRec_SRC_Read_close(void **src);
int StarRec_SRC_Read_getParam(void *src, int param, unsigned int *out);
int StarRec_SRC_Read_putData(void *src, const short *samples, unsigned int count, unsigned int *done);
int StarRec_SRC_Read_process(void *src, short *samples, unsigned int count, unsigned int *done);
int StarRec_ANS_Encoder_Init(void **encoder);
int StarRec_ANS_Encoder_DeInit(void **encoder);
int StarRec_ANS_Encoder_Reset(void *encoder);
unsigned int StarRec_ANS_Encoder_GetMaxInputDataBlockSize(void *encoder);
int StarRec_ANS_Encoder_Encode(void *encoder, const short *samples, unsigned int count, void **packet, unsigned int *size);
int StarRec_ANS_Encoder_EndEncode(void *encoder, void **packet, unsigned int *size);
int StarRec_ANS_Encoder_GetHeader(void *encoder, char **header, unsigned int *size);
int StarRec_ANS_Encoder_GetFooter(void *encoder, void **packet, unsigned int *size);
int DecoderANS_FireCallback_2(struct EncoderAns *codec, void **msg, int event) __asm__("FUN_080a1f90");
void *EncoderAns_Thread(void *arg) __asm__("FUN_080a20a8");

static __inline__ int updateHeader(struct EncoderAns *codec)
{
    char *header = 0;
    int ret = 0;
    unsigned int written = 0;
    unsigned int size = 0;
    unsigned int rate;

    if (codec->encoder == 0) {
        ret = 1;
    } else if (codec->output == 0) {
        ret = 1;
    } else if (codec->src == 0) {
        ret = 1;
    } else if (codec->state != 3) {
        ret = 2;
    } else if (StarRec_ANS_Encoder_GetHeader(codec->encoder, &header, &size) != 0) {
        ret = 8;
    } else if (StarRec_IoSeek(codec->output, 0, 0) != 0) {
        ret = 8;
    } else if (StarRec_SRC_Read_getParam(codec->src, 3, &rate) != 0) {
        ret = 8;
    } else {
        switch (rate) {
        case 8000:
            header[3] = '1';
            break;
        case 11025:
            header[3] = '2';
            break;
        case 22050:
            header[3] = 0;
            break;
        case 44100:
            header[3] = '3';
            break;
        default:
            ret = 8;
            break;
        }
        if (ret == 0) {
            if (StarRec_IoWrite(codec->output, header, size, &written) != 0)
                ret = 8;
        }
    }
    return ret;
}

void *EncoderAns_Thread(void *arg)
{
    struct EncoderAns *codec = 0;
    void *msg = 0;
    void *packet = 0;
    void *data = 0;
    unsigned int got = 0;
    unsigned int written = 0;
    unsigned int size = 0;
    unsigned int count;
    unsigned int done;
    int ret = 0;
    int last = 0;
    int ended = 0;
    int footer = 0;
    int header = 0;
    int opened = 0;
    int flush = 0;
    int wait = 0;
    int phase = 0;
    unsigned int fill = 0;
    unsigned int offset = 0;
    short *samples = 0;
    unsigned int block;

    codec = arg;
    if (codec == 0) {
        ret = 1;
    } else if (codec->sema == 0) {
        ret = 1;
    } else if (codec->encoder != 0) {
        ret = 1;
    } else if (codec->queue == 0) {
        ret = 1;
    } else if (codec->mutex == 0) {
        ret = 1;
    } else if (StarRec_ANS_Encoder_Init(&codec->encoder) != 0) {
        ret = 8;
    } else {
        block = StarRec_ANS_Encoder_GetMaxInputDataBlockSize(codec->encoder);
        codec->f60 = internStarRec_PAL_calloc(block, sizeof(short));
        if (codec->f60 == 0) {
            ret = 3;
        } else {
            samples = internStarRec_PAL_calloc(block * 6, sizeof(short));
            if (samples == 0) {
                ret = 3;
            } else if (StarRec_SRC_Read_open(&codec->src, codec->rates) != 0) {
                ret = 8;
            } else {
                opened = 1;
                codec->threaded = 1;
                if (StarRec_PAL_SemaSignal(codec->sema) != 0)
                    ret = 8;
                while (codec->state != 5 && phase != 6 && ret == 0) {
                    if (codec->state == 4) {
                        last = 0;
                        ended = 0;
                        footer = 0;
                        header = 0;
                        flush = 0;
                        wait = 0;
                        phase = 5;
                        if (data != 0)
                            DecoderANS_FireCallback_2(codec, &data, 3);
                        else if (msg != 0)
                            DecoderANS_FireCallback_2(codec, &msg, 3);
                    }
                    switch (phase) {
                    case 0:
                        if (MsgQueue_ReceiveMsg(codec->queue, &msg) != 0) {
                            ret = 8;
                        } else if (codec->state == 0) {
                            ret = 8;
                        } else if (codec->state == 5) {
                            phase = 6;
                        } else if (codec->state == 4) {
                            last = 0;
                            ended = 0;
                            footer = 0;
                            header = 0;
                            flush = 0;
                            wait = 0;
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
                        if (data == 0 && flush != 1) {
                            ret = 8;
                        } else {
                            int err = 0;

                            got = 0;
                            if (StarRec_SRC_getInfo(codec->src, 5, &count) != 0) {
                                ret = 8;
                                break;
                            }
                            if (codec->rates->input != codec->rates->output) {
                                if (flush == 1) {
                                    if (wait == 0) {
                                        got = count * 2;
                                        StarRec_PAL_memset(samples, 0, got);
                                    }
                                } else {
                                    err = StarRec_IoRead(data, samples + fill / 2, count * 2, &got);
                                }
                            } else {
                                err = StarRec_IoRead(data, (short *)codec->f60 + fill / 2, block * 2 - fill, &got);
                            }
                            switch (err) {
                            case 0:
                                if (codec->rates->input != codec->rates->output) {
                                    if (wait == 0) {
                                        unsigned int frames;

                                        if (got & 1) {
                                            ret = 8;
                                            break;
                                        }
                                        frames = 0;
                                        done = 0;
                                        if (StarRec_SRC_Read_putData(codec->src, samples, got / 2, &done) != 0) {
                                            ret = 8;
                                        } else if (StarRec_SRC_getInfo(codec->src, 5, &count) != 0) {
                                            ret = 8;
                                        } else if (count == 0) {
                                            if (StarRec_SRC_Read_process(codec->src, codec->f60, block, &done) != 0)
                                                ret = 8;
                                            else
                                                frames = block;
                                        }
                                        fill += frames * 2;
                                        if (block == fill / 2) {
                                            fill = 0;
                                            phase = 2;
                                            if (flush == 1 && got > 13)
                                                wait = 1;
                                        }
                                    } else {
                                        wait = 0;
                                        phase = 4;
                                    }
                                } else {
                                    fill += got;
                                    if (block * 2 == fill) {
                                        fill = 0;
                                        phase = 2;
                                    }
                                }
                                break;
                            case 5:
                                if (DecoderANS_FireCallback_2(codec, &data, 0) != 0)
                                    ret = 8;
                                else
                                    phase = 0;
                                break;
                            default:
                                if (DecoderANS_FireCallback_2(codec, &data, 5) != 0) {
                                    ret = 8;
                                } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                    ret = 8;
                                } else {
                                    codec->state = 4;
                                    if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                        ret = 8;
                                }
                                break;
                            }
                        }
                        break;
                    case 2: {
                        unsigned int samplesIn = 0;

                        size = 0;
                        packet = 0;
                        samplesIn = block;
                        if (last == 1) {
                            samplesIn = fill / 2;
                            fill = 0;
                        }
                        if (StarRec_ANS_Encoder_Encode(codec->encoder, codec->f60, samplesIn, &packet, &size) != 0) {
                            ret = 8;
                        } else if (size != 0) {
                            phase = 3;
                        } else if (last == 1) {
                            phase = 4;
                            last = 0;
                        } else {
                            phase = 1;
                        }
                        break;
                    }
                    case 3:
                        if (codec->output == 0) {
                            ret = 8;
                        } else {
                            int err = 0;

                            written = 0;
                            err = StarRec_IoWrite(codec->output, packet, size, &written);
                            switch (err) {
                            case 0:
                                offset += written;
                                if (size == offset) {
                                    if (last == 1) {
                                        last = 0;
                                        phase = 4;
                                    } else if (ended == 1) {
                                        phase = 4;
                                    } else if (footer == 1) {
                                        phase = 4;
                                    } else {
                                        phase = 1;
                                    }
                                    offset = 0;
                                }
                                break;
                            case 5:
                                if (DecoderANS_FireCallback_2(codec, &codec->output, 1) != 0)
                                    ret = 8;
                                else
                                    phase = 0;
                                break;
                            default:
                                if (DecoderANS_FireCallback_2(codec, &data, 5) != 0) {
                                    ret = 8;
                                } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                    ret = 8;
                                } else {
                                    codec->state = 4;
                                    if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                        ret = 8;
                                }
                                break;
                            }
                        }
                        break;
                    case 4:
                        if (flush == 0 && codec->rates->input != codec->rates->output) {
                            phase = 1;
                            flush = 1;
                        } else if (fill != 0) {
                            phase = 2;
                            last = 1;
                        } else {
                            last = 0;
                            packet = 0;
                            size = 0;
                            if (ended == 0) {
                                if (StarRec_ANS_Encoder_EndEncode(codec->encoder, &packet, &size) != 0) {
                                    ret = 8;
                                } else if (size != 0) {
                                    ended = 1;
                                    phase = 3;
                                } else {
                                    ended = 1;
                                }
                            } else if (footer == 0) {
                                if (StarRec_ANS_Encoder_GetFooter(codec->encoder, &packet, &size) != 0) {
                                    ret = 8;
                                } else if (size != 0) {
                                    footer = 1;
                                    phase = 3;
                                } else {
                                    footer = 1;
                                }
                            } else {
                                if (header == 0) {
                                    if (updateHeader(codec) != 0)
                                        ret = 8;
                                    header = 1;
                                }
                                phase = 5;
                            }
                        }
                        break;
                    case 5:
                        if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                            ret = 8;
                        } else if (StarRec_ANS_Encoder_Reset(codec->encoder) != 0 || EncoderAns_Close(codec) != 0) {
                            StarRec_PAL_MutexSignal(codec->mutex);
                            ret = 8;
                        } else {
                            offset = 0;
                            fill = 0;
                            last = 0;
                            ended = 0;
                            footer = 0;
                            header = 0;
                            flush = 0;
                            wait = 0;
                            phase = 0;
                            if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                ret = 8;
                        }
                        break;
                    default:
                        ret = 8;
                        break;
                    }
                }
            }
        }
        if (StarRec_ANS_Encoder_DeInit(&codec->encoder) != 0)
            ret = 8;
        else
            codec->encoder = 0;
        if (samples != 0)
            internStarRec_PAL_free(samples);
        if (opened == 1) {
            if (StarRec_SRC_Read_close(&codec->src) != 0)
                ret = 8;
        }
    }
    if (codec != 0) {
        codec->threaded = 0;
        if (ret != 0) {
            if (msg != 0)
                DecoderANS_FireCallback_2(codec, &msg, 5);
            else if (data != 0)
                DecoderANS_FireCallback_2(codec, &data, 5);
            else
                DecoderANS_FireCallback_2(codec, 0, 5);
        }
    }
    return 0;
}
