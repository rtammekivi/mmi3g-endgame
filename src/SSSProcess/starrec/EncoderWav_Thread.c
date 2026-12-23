/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct WavHeader {
    char riff[4];
    unsigned int size;
    char wave[4];
    char fmt[4];
    unsigned int fmtSize;
    unsigned short format;
    unsigned short channels;
    unsigned int rate;
    unsigned int byteRate;
    unsigned short align;
    unsigned short bits;
    char data[4];
    unsigned int dataSize;
};

#define IS_STOPPED(codec) ((codec)->state == 4 || (codec)->state == 5)

extern struct WavHeader wav_header __asm__("d_0818069c");

int StarRec_PAL_SemaWait(void *sema);
void *memset(void *p, int c, unsigned int size);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
int StarRec_IoRead(void *io, void *data, unsigned int size, unsigned int *got);
int StarRec_IoSeek(void *io, int offset, int whence);
int StarRec_SRC_Write_open(void **src, struct CodecRates *rates);
int StarRec_SRC_Write_close(void **src);
int StarRec_SRC_Write_process(void *src, const short *samples, unsigned int count, unsigned int *produced);
int StarRec_SRC_Write_getData(void *src, short *samples, unsigned int count, unsigned int *frames);
int EncoderWav_FireCallback(struct EncoderWav *codec, void **msg, int event) __asm__("FUN_080a0044");
void *EncoderWav_Thread(void *arg) __asm__("FUN_080a0164");

static __inline__ void swapShort(unsigned short *p)
{
    *p = (*p << 8) | (*p >> 8);
}

static __inline__ void swapInt(unsigned int *p)
{
    *p = (*p << 24) | ((*p & 0xff00) << 8) | ((*p & 0xff0000) >> 8) | (*p >> 24);
}

static __inline__ int updateHeader(struct EncoderWav *codec)
{
    int ret = 0;
    unsigned int written = 0;

    if (codec->rates == 0) {
        ret = 1;
    } else if (codec->f8 <= 0) {
        ret = 8;
    } else {
        wav_header.riff[0] = 'R';
        wav_header.riff[1] = 'I';
        wav_header.riff[2] = 'F';
        wav_header.riff[3] = 'F';
        wav_header.size = codec->f8 + 36;
        wav_header.wave[0] = 'W';
        wav_header.wave[1] = 'A';
        wav_header.wave[2] = 'V';
        wav_header.wave[3] = 'E';
        wav_header.fmt[0] = 'f';
        wav_header.fmt[1] = 'm';
        wav_header.fmt[2] = 't';
        wav_header.fmt[3] = ' ';
        wav_header.fmtSize = 16;
        wav_header.format = 1;
        wav_header.channels = 1;
        wav_header.rate = codec->rates->output;
        wav_header.byteRate = codec->rates->output * 2;
        wav_header.align = 2;
        wav_header.bits = 16;
        wav_header.data[0] = 'd';
        wav_header.data[1] = 'a';
        wav_header.data[2] = 't';
        wav_header.data[3] = 'a';
        wav_header.dataSize = codec->f8;
        if (codec->endianess == 1) {
            swapInt(&wav_header.size);
            swapInt(&wav_header.fmtSize);
            swapShort(&wav_header.format);
            swapShort(&wav_header.channels);
            swapInt(&wav_header.rate);
            swapInt(&wav_header.byteRate);
            swapShort(&wav_header.align);
            swapShort(&wav_header.bits);
            swapInt(&wav_header.dataSize);
        }
        if (StarRec_IoSeek(codec->output, 0, 0) != 0)
            ret = 8;
        else if (StarRec_IoWrite(codec->output, &wav_header, sizeof(wav_header), &written) != 0)
            ret = 8;
    }
    return ret;
}

static __inline__ int encode(struct EncoderWav *codec, void **msg, short *samples)
{
    int ret = 0;
    int err = 0;
    int running = 1;
    int flush = 0;
    unsigned int got;
    unsigned int produced;
    unsigned int frames;
    unsigned int written;
    unsigned int pos;
    unsigned int offset;
    unsigned int done;
    short *in;
    short *out;
    short silence[7];

    got = 0;
    written = 0;
    frames = 0;
    pos = 0;
    memset(silence, 0, sizeof(silence));

    if (codec == 0 || msg == 0 || samples == 0) {
        ret = 1;
    } else {
        while (!IS_STOPPED(codec) && ret == 0 && err != 5 && running == 1) {
            got = 0;
            err = StarRec_IoRead(*msg, samples, codec->config->frameSize, &got);
            switch (err) {
            case 0:
                break;
            case 5:
                ret = EncoderWav_FireCallback(codec, msg, 0);
                if (ret == 0)
                    flush = 1;
                break;
            default:
                ret = EncoderWav_FireCallback(codec, msg, 5);
                if (ret != 0) {
                    ret = 8;
                } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                    ret = 8;
                } else {
                    running = 0;
                    codec->state = 4;
                    codec->f28 = 1;
                    if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                        ret = 8;
                }
                break;
            }
            if (ret == 0 && running) {
                in = 0;
                out = 0;
                if (codec->endianess == 1) {
                    if (got != 0) {
                        int i;

                        for (i = 0; i < (int)got / 2; i++)
                            samples[i] = ((unsigned short)(samples[i] & 0xff) << 8) | ((unsigned short)(samples[i] & 0xff00) >> 8);
                    }
                }
                offset = 0;
                done = 0;
                if (codec->rates->input != codec->rates->output) {
                    if (flush == 1) {
                        got = 14;
                        in = silence;
                        flush = 0;
                    } else {
                        in = samples;
                    }
                } else {
                    out = samples;
                    frames = (int)got / 2;
                }
                while (!IS_STOPPED(codec) && ret == 0 && running == 1 && got != done) {
                    unsigned int count;

                    produced = 0;
                    count = 0;
                    written = 0;
                    if (frames == 0 && in != 0) {
                        count = (int)got / 2 - pos < codec->rates->f16 ? got / 2 - pos : codec->rates->f16;
                        if (StarRec_SRC_Write_process(codec->src, in + pos, count, &produced) != 0) {
                            ret = 8;
                        } else {
                            pos += count;
                            if (StarRec_SRC_Write_getData(codec->src, codec->buffer, produced, &frames) != 0) {
                                ret = 8;
                            } else if (frames == 0) {
                                out = 0;
                                pos = 0;
                                done = got;
                                offset = 0;
                            } else {
                                out = codec->buffer;
                            }
                        }
                    }
                    if (ret == 0 && out != 0) {
                        int err = 0;

                        err = StarRec_IoWrite(codec->output, out + offset / 2, frames * 2 - offset, &written);
                        switch (err) {
                        case 0:
                            codec->f8 += written;
                            offset += written;
                            if (codec->rates->input == codec->rates->output) {
                                done = offset;
                                pos = 0;
                            }
                            if (frames * 2 == offset) {
                                if (pos * 2 == got) {
                                    done = pos * 2;
                                    pos = 0;
                                }
                                frames = 0;
                                offset = 0;
                            }
                            break;
                        case 5:
                            if (codec->headerWritten == 1 && got != written + offset) {
                                ret = 8;
                            } else {
                                ret = EncoderWav_FireCallback(codec, &codec->output, 1);
                                if (ret == 0) {
                                    if (StarRec_PAL_SemaWait(codec->sema) != 0)
                                        ret = 8;
                                }
                            }
                            break;
                        default:
                            ret = EncoderWav_FireCallback(codec, msg, 5);
                            if (ret != 0) {
                                ret = 8;
                            } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                ret = 8;
                            } else {
                                running = 0;
                                codec->state = 4;
                                codec->f28 = 1;
                                if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                    ret = 8;
                            }
                            break;
                        }
                    }
                }
            }
        }
        if (codec->state == 4 && *msg != 0)
            EncoderWav_FireCallback(codec, msg, 3);
    }
    return ret;
}

void *EncoderWav_Thread(void *arg)
{
    int ret = 0;
    struct EncoderWav *codec = 0;
    void *msg = 0;
    short *samples = 0;
    short silence[7] = {0};

    codec = arg;
    if (codec == 0) {
        ret = 1;
    } else {
        codec->threaded = 1;
        codec->f28 = 0;
        samples = internStarRec_PAL_calloc(codec->config->frameSize, 1);
        if (samples == 0) {
            ret = 3;
            codec->threaded = 0;
        } else {
            if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
                ret = 8;
            } else if (StarRec_PAL_SemaSignal(codec->started) != 0) {
                ret = 8;
            } else {
                while (codec->state != 5 && ret == 0) {
                    if (MsgQueue_ReceiveMsg(codec->queue, &msg) != 0) {
                        ret = 8;
                    } else if (codec->state == 4 || (codec->state == 3 && msg == 0)) {
                        if (codec->state == 3 && codec->headerWritten == 1 && msg == 0) {
                            if (updateHeader(codec) != 0)
                                ret = 8;
                        }
                        if (codec->state == 4 && msg != 0) {
                            if (EncoderWav_FireCallback(codec, &msg, 3) != 0)
                                ret = 8;
                            codec->f28 = 1;
                        }
                        if (ret == 0) {
                            if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                ret = 8;
                            } else {
                                ret = EncoderWav_Close(codec);
                                if (ret == 0 && codec->f28 == 1) {
                                    unsigned int produced = 0;
                                    unsigned int left = 0;

                                    if (StarRec_SRC_Write_process(codec->src, silence, 0, &produced) != 0)
                                        ret = 8;
                                    else if (StarRec_SRC_Write_getData(codec->src, codec->buffer, produced, &left) != 0)
                                        ret = 8;
                                    codec->f28 = 0;
                                }
                                if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                    ret = 8;
                            }
                        }
                    } else if (msg != 0) {
                        ret = encode(codec, &msg, samples);
                    }
                }
            }
            if (StarRec_SRC_Write_close(&codec->src) != 0)
                ret = 8;
        }
    }
    if (samples != 0)
        internStarRec_PAL_free(samples);
    if (codec != 0)
        codec->threaded = 0;
    if (ret != 0 && codec != 0) {
        if (msg != 0)
            EncoderWav_FireCallback(codec, &msg, 5);
        else
            EncoderWav_FireCallback(codec, 0, 5);
    }
    return 0;
}
