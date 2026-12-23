/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct Wbd11Stream {
    unsigned char *in;
    short *out;
};

int StarRec_PAL_SemaWait(void *sema);
void *StarRec_PAL_memset(void *p, int c, unsigned int size);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
int StarRec_IoRead(void *io, void *data, unsigned int size, unsigned int *got);
int StarRec_SRC_Write_open(void **src, struct CodecRates *rates);
int StarRec_SRC_Write_close(void **src);
int StarRec_SRC_Write_process(void *src, const short *samples, unsigned int count, unsigned int *produced);
int StarRec_SRC_Write_getData(void *src, short *samples, unsigned int count, unsigned int *frames);
struct Wbd11Stream *Wbd11Stream_Create(void) __asm__("FUN_080dab34");
int Wbd11Stream_Free(struct Wbd11Stream *stream) __asm__("FUN_080dacb4");
int Wbd11Stream_Reset(struct Wbd11Stream *stream) __asm__("FUN_080dace8");
int Wbd11Stream_Process(struct Wbd11Stream *stream) __asm__("FUN_080daef0");
int DecoderWbd11_FireCallback(struct DecoderWbd11 *codec, void **msg, int event) __asm__("FUN_080a2f04");
void *DecoderWbd11_Thread(void *arg) __asm__("FUN_080a3030");

void *DecoderWbd11_Thread(void *arg)
{
    int ret = 0;
    unsigned int produced;
    int last = 0;
    int flush = 0;
    struct DecoderWbd11 *codec = 0;
    void *msg = 0;
    void *data = 0;
    unsigned int got = 0;
    unsigned int fill = 0;
    unsigned int written = 0;
    unsigned int offset = 0;
    int phase = 0;
    unsigned int frames = 0;
    unsigned char packet[31] = {0};
    short samples[240] = {0};
    short *out = 0;
    short silence[7] = {0};
    int opened;
    struct Wbd11Stream *stream;

    codec = arg;
    if (codec == 0) {
        ret = 1;
    } else {
        codec->threaded = 1;
        stream = Wbd11Stream_Create();
        if (stream == 0) {
            ret = 10;
        } else if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
            ret = 10;
        } else {
            opened = 1;
            if (StarRec_PAL_SemaSignal(codec->started) != 0) {
                ret = 10;
            } else {
                stream->in = packet;
                stream->out = samples;
            }
            while (codec->state != 5 && phase != 6 && ret == 0) {
                if (codec->state == 4) {
                    last = 0;
                    flush = 1;
                    phase = 5;
                    if (data != 0)
                        DecoderWbd11_FireCallback(codec, &data, 3);
                    else if (msg != 0)
                        DecoderWbd11_FireCallback(codec, &msg, 3);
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
                        phase = 5;
                        flush = 1;
                    } else if (msg == 0) {
                        if (codec->state == 3)
                            phase = 4;
                    } else {
                        void *next = msg;

                        msg = 0;
                        data = next;
                        phase = 1;
                    }
                    break;
                case 1: {
                    int err = 0;

                    got = 0;
                    err = StarRec_IoRead(data, stream->in + fill, 31 - fill, &got);
                    switch (err) {
                    case 0:
                        fill += got;
                        if (fill == 31) {
                            fill = 0;
                            phase = 2;
                        }
                        break;
                    case 5:
                        if (DecoderWbd11_FireCallback(codec, &data, 0) != 0)
                            ret = 10;
                        else
                            phase = 0;
                        break;
                    default:
                        if (DecoderWbd11_FireCallback(codec, &data, 5) != 0) {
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
                    break;
                }
                case 2:
                    if (Wbd11Stream_Process(stream) != 0)
                        ret = 10;
                    else
                        phase = 3;
                    break;
                case 3: {
                    int err = 0;

                    written = 0;
                    if (codec->output == 0) {
                        ret = 10;
                    } else if (offset & 1) {
                        ret = 10;
                    } else {
                        struct CodecRates *rates = codec->rates;
                        produced = 0;
                        if (rates->input == rates->output) {
                            out = stream->out;
                            frames = 240;
                        } else if (frames == 0) {
                            unsigned int count;

                            if (flush == 1) {
                                count = 7;
                                stream->out = silence;
                            } else {
                                count = 240;
                            }
                            if (StarRec_SRC_Write_process(codec->src, stream->out, count, &produced) != 0) {
                                ret = 10;
                            } else if (StarRec_SRC_Write_getData(codec->src, codec->buffer, produced, &frames) != 0) {
                                ret = 10;
                            } else if (frames == 0) {
                                out = 0;
                                phase = 1;
                                frames = 0;
                                offset = 0;
                            } else {
                                out = codec->buffer;
                            }
                            if (flush == 1)
                                stream->out = samples;
                        }
                        if (ret == 0 && out != 0) {
                            err = StarRec_IoWrite(codec->output, out + offset / 2, frames * 2 - offset, &written);
                            switch (err) {
                            case 0:
                                offset += written;
                                if (frames * 2 == offset) {
                                    if (flush == 1) {
                                        phase = 5;
                                        flush = 0;
                                    } else if (last == 1) {
                                        if (codec->rates->input == codec->rates->output) {
                                            flush = 0;
                                            phase = 5;
                                        } else {
                                            flush = 1;
                                        }
                                    } else {
                                        phase = 1;
                                    }
                                    offset = 0;
                                    frames = 0;
                                }
                                break;
                            case 5:
                                if (DecoderWbd11_FireCallback(codec, &codec->output, 1) != 0)
                                    ret = 10;
                                else if (StarRec_PAL_SemaWait(codec->sema) != 0)
                                    ret = 10;
                                else if (codec->output == 0)
                                    phase = 0;
                                break;
                            default:
                                if (DecoderWbd11_FireCallback(codec, &data, 5) != 0) {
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
                        if (fill != 31)
                            StarRec_PAL_memset(packet + fill, 0, 31 - fill);
                        phase = 2;
                    } else {
                        flush = 1;
                        phase = 3;
                        if (codec->rates->input == codec->rates->output) {
                            flush = 0;
                            phase = 5;
                        }
                    }
                    last = 1;
                    break;
                case 5:
                    if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                        ret = 10;
                    } else if (Wbd11Stream_Reset(stream) != 0 || DecoderWbd11_Close(codec) != 0) {
                        StarRec_PAL_MutexSignal(codec->mutex);
                        ret = 10;
                    } else {
                        offset = 0;
                        fill = 0;
                        last = 0;
                        phase = 0;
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
            if (Wbd11Stream_Free(stream) != 0)
                ret = 10;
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
                DecoderWbd11_FireCallback(codec, &msg, 5);
            else
                DecoderWbd11_FireCallback(codec, 0, 5);
        }
    }
    return 0;
}
