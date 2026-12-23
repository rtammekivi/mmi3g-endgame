/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct Wbe11Stream {
    short *in;
    unsigned char *out;
};

int StarRec_PAL_SemaWait(void *sema);
void *StarRec_PAL_memset(void *p, int c, unsigned int size);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
int StarRec_IoRead(void *io, void *data, unsigned int size, unsigned int *got);
int StarRec_SRC_getInfo(void *src, int what, unsigned int *out);
int StarRec_SRC_Read_open(void **src, struct CodecRates *rates);
int StarRec_SRC_Read_close(void **src);
int StarRec_SRC_Read_putData(void *src, const short *samples, unsigned int count, unsigned int *done);
int StarRec_SRC_Read_process(void *src, short *samples, unsigned int count, unsigned int *done);
struct Wbe11Stream *Wbe11Stream_Create(void) __asm__("FUN_080db1d0");
int Wbe11Stream_Free(struct Wbe11Stream *stream) __asm__("FUN_080db21c");
int Wbe11Stream_Reset(struct Wbe11Stream *stream) __asm__("FUN_080db230");
int Wbe11Stream_Process(struct Wbe11Stream *stream) __asm__("FUN_080db258");
int EncoderWbe11_FireCallback(struct EncoderWbe11 *codec, void **msg, int event) __asm__("FUN_080a3c4c");
void *EncoderWbe11_Thread(void *arg) __asm__("FUN_080a3d68");

void *EncoderWbe11_Thread(void *arg)
{
    struct EncoderWbe11 *codec = 0;
    void *msg = 0;
    void *data = 0;
    int ret = 0;
    unsigned int count;
    unsigned int got = 0;
    unsigned int done;
    unsigned int written = 0;
    int last = 0;
    int flush = 0;
    int wait = 0;
    struct Wbe11Stream *stream;
    unsigned int fill = 0;
    unsigned int offset = 0;
    int phase = 0;
    short *samples;
    int opened;
    int err;
    unsigned char packet[31] = {0};

    codec = arg;
    if (codec == 0) {
        ret = 1;
    } else {
        codec->threaded = 1;
        stream = Wbe11Stream_Create();
        if (stream == 0) {
            ret = 8;
        } else if (StarRec_SRC_Read_open(&codec->src, codec->rates) != 0) {
            ret = 8;
        } else {
            opened = 1;
            samples = internStarRec_PAL_calloc(0x400, sizeof(short));
            if (samples == 0) {
                ret = 3;
            } else if (StarRec_PAL_SemaSignal(codec->started) != 0) {
                ret = 8;
            } else {
                stream->in = codec->buffer;
                stream->out = packet;
                while (codec->state != 5 && phase != 6 && ret == 0) {
                    if (codec->state == 4) {
                        last = 0;
                        flush = 0;
                        wait = 0;
                        phase = 5;
                        if (data != 0)
                            EncoderWbe11_FireCallback(codec, &data, 3);
                        else if (msg != 0)
                            EncoderWbe11_FireCallback(codec, &msg, 3);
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
                            phase = 5;
                            flush = 0;
                            wait = 0;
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
                        if ((data == 0 && flush != 1) || (fill & 1)) {
                            ret = 8;
                        } else {
                            err = 0;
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
                                err = StarRec_IoRead(data, codec->buffer + fill / 2, 480 - fill, &got);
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
                                            if (StarRec_SRC_Read_process(codec->src, codec->buffer, 240, &done) != 0)
                                                ret = 8;
                                            else
                                                frames = 240;
                                        }
                                        fill += frames * 2;
                                        if (fill == 480) {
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
                                    if (fill == 480) {
                                        fill = 0;
                                        phase = 2;
                                    }
                                }
                                break;
                            case 5:
                                if (EncoderWbe11_FireCallback(codec, &data, 0) != 0)
                                    ret = 8;
                                else
                                    phase = 0;
                                break;
                            default:
                                if (EncoderWbe11_FireCallback(codec, &data, 5) != 0) {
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
                    case 2:
                        if (Wbe11Stream_Process(stream) != 0)
                            ret = 8;
                        else
                            phase = 3;
                        break;
                    case 3: {
                        int err = 0;

                        written = 0;
                        err = StarRec_IoWrite(codec->output, stream->out + offset, 31 - offset, &written);
                        switch (err) {
                        case 0:
                            offset += written;
                            if (offset == 31) {
                                if (last == 1)
                                    phase = 5;
                                else
                                    phase = 1;
                                offset = 0;
                            }
                            break;
                        case 5:
                            if (EncoderWbe11_FireCallback(codec, &codec->output, 1) != 0)
                                ret = 8;
                            else if (StarRec_PAL_SemaWait(codec->sema) != 0)
                                ret = 8;
                            else if (codec->output == 0)
                                phase = 0;
                            break;
                        default:
                            if (EncoderWbe11_FireCallback(codec, &data, 5) != 0) {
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
                        break;
                    }
                    case 4:
                        if (flush == 0 && codec->rates->input != codec->rates->output) {
                            phase = 1;
                            flush = 1;
                        } else if (fill != 0) {
                            if (fill != 480)
                                StarRec_PAL_memset(codec->buffer + fill / 2, 0, 480 - fill);
                            phase = 2;
                        } else {
                            phase = 5;
                        }
                        last = 1;
                        break;
                    case 5:
                        if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                            ret = 8;
                        } else if (Wbe11Stream_Reset(stream) != 0 || EncoderWbe11_Close(codec) != 0) {
                            StarRec_PAL_MutexSignal(codec->mutex);
                            ret = 8;
                        } else {
                            offset = 0;
                            fill = 0;
                            last = 0;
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
            if (Wbe11Stream_Free(stream) != 0)
                ret = 8;
            if (samples != 0)
                internStarRec_PAL_free(samples);
            if (opened == 1) {
                if (StarRec_SRC_Read_close(&codec->src) != 0)
                    ret = 8;
            }
        }
    }
    if (codec != 0) {
        codec->threaded = 0;
        if (ret != 0)
        {
            if (msg != 0)
                EncoderWbe11_FireCallback(codec, &msg, 5);
            else if (data != 0)
                EncoderWbe11_FireCallback(codec, &data, 5);
            else
                EncoderWbe11_FireCallback(codec, 0, 5);
        }
    }
    return 0;
}
