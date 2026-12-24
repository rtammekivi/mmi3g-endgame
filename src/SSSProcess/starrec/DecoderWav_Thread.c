/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct WavChunk {
    char id[4];
    unsigned int size;
};

struct WavHeader {
    struct WavChunk riff;
    char wave[4];
    struct WavChunk fmt;
    short format;
    short channels;
    int rate;
    int byteRate;
    short align;
    short bits;
    char data[4];
    int dataSize;
};

#define IS_STOPPED(codec) ((codec)->state == 4 || (codec)->state == 5)

int StarRec_PAL_SemaWait(void *sema);
void *memset(void *p, int c, unsigned int size);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
int StarRec_IoRead(void *io, void *data, unsigned int size, unsigned int *got);
int StarRec_SRC_Write_open(void **src, struct CodecRates *rates);
int StarRec_SRC_Write_close(void **src);
int StarRec_SRC_Write_process(void *src, const short *samples, unsigned int count, unsigned int *produced);
int StarRec_SRC_Write_getData(void *src, short *samples, unsigned int count, unsigned int *frames);
int DecoderWav_FireCallback(struct DecoderWav *codec, void **msg, int event) __asm__("FUN_0809ef98");
void *DecoderWav_Thread(void *arg) __asm__("FUN_0809f110");

#define SWAP_SHORT(x) \
    (((unsigned short)((x) & 0xff) << 8) | ((unsigned short)((x) & 0xff00) >> 8))
#define SWAP_INT(x) \
    (((unsigned int)((x) & 0xff) << 24) | ((unsigned int)((x) & 0xff00) << 8) | \
     ((unsigned int)((x) & 0xff0000) >> 8) | ((unsigned int)((x) & 0xff000000) >> 24))

static __inline__ void swapChunk(struct WavChunk *chunk)
{
    chunk->size = SWAP_INT(chunk->size);
}

static __inline__ int readHeader(struct DecoderWav *codec, void **msg)
{
    int rate;
    int ret = 0;
    struct WavHeader header;
    unsigned int got = 0;

    if (*msg == 0) {
        ret = 1;
    } else if (codec->src == 0) {
        ret = 1;
    } else if (codec->rates == 0) {
        ret = 1;
    } else if (StarRec_IoRead(*msg, &header, sizeof(header), &got) != 0) {
        ret = 10;
    } else {
        if (codec->endianess == 1) {
            swapChunk(&header.riff);
            swapChunk(&header.fmt);
            header.format = SWAP_SHORT(header.format);
            header.channels = SWAP_SHORT(header.channels);
            header.rate = SWAP_INT(header.rate);
            header.byteRate = SWAP_INT(header.byteRate);
            header.align = SWAP_SHORT(header.align);
            header.bits = SWAP_SHORT(header.bits);
            header.dataSize = SWAP_INT(header.dataSize);
        }
        if (header.format != 1) {
            ret = 10;
        } else if (header.channels != 1) {
            ret = 10;
        } else if (header.align != codec->config->f4) {
            ret = 10;
        } else if (header.dataSize <= 0) {
            ret = 10;
        } else if (header.rate < 1000) {
            ret = 10;
        } else {
            codec->f8[0] = header.dataSize;
            codec->f8[1] = 0;
            codec->f8[2] = header.rate;
            rate = codec->rates->input;
            if (codec->f8[2] != rate) {
                codec->rates->input = codec->f8[2];
                if (StarRec_SRC_Write_close(&codec->src) != 0) {
                    ret = 10;
                } else if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
                    ret = 10;
                    codec->rates->input = rate;
                    StarRec_SRC_Write_open(&codec->src, codec->rates);
                }
            }
        }
    }
    return ret;
}

static __inline__ int decode(struct DecoderWav *codec, void **msg, short *samples)
{
    int ret = 0;
    int err = 0;
    int running = 1;
    int flush = 0;
    unsigned int got;
    unsigned int produced;
    unsigned int frames;
    unsigned int written;
    unsigned int offset;
    unsigned int done;
    unsigned int pos;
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
        if (codec->readHeader == 1) {
            ret = readHeader(codec, msg);
            if (ret != 0) {
                ret = DecoderWav_FireCallback(codec, msg, 5);
                if (ret == 0)
                    running = 0;
            }
            codec->readHeader = 0;
        }
        if (ret == 0 && running == 1) {
            while (!IS_STOPPED(codec) && ret == 0 && running == 1 && err != 5) {
                got = 0;
                if (codec->f8[0] == codec->f8[1] && codec->f8[0] > 0) {
                    err = 5;
                } else {
                    int size;

                    if (codec->f8[0] > 0 && codec->f8[0] < codec->config->frameSize + codec->f8[1])
                        size = codec->f8[0] - codec->f8[1];
                    else
                        size = codec->config->frameSize;
                    err = StarRec_IoRead(*msg, samples, size, &got);
                }
                switch (err) {
                case 0:
                    codec->f8[1] += got;
                    break;
                case 5:
                    ret = DecoderWav_FireCallback(codec, msg, 0);
                    if (ret == 0 && codec->f8[0] == codec->f8[1])
                        flush = 1;
                    break;
                default:
                    ret = DecoderWav_FireCallback(codec, msg, 5);
                    if (ret != 0) {
                        ret = 10;
                    } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                        ret = 10;
                    } else {
                        running = 0;
                        codec->state = 4;
                        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                            ret = 10;
                    }
                    break;
                }
                if (ret == 0 && running == 1) {
                    in = 0;
                    out = 0;
                    if (codec->endianess == 1 && (int)codec->header == 1) {
                        if (got != 0) {
                            int i;

                            for (i = 0; i < (int)got / 2; i++)
                                samples[i] = SWAP_SHORT(samples[i]);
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
                                ret = 10;
                            } else {
                                pos += count;
                                if (StarRec_SRC_Write_getData(codec->src, codec->buffer, produced, &frames) != 0) {
                                    ret = 10;
                                } else if (frames == 0) {
out = 0;done = got;pos = 0;offset = 0;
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
                                ret = DecoderWav_FireCallback(codec, &codec->output, 1);
                                if (ret == 0) {
                                    if (StarRec_PAL_SemaWait(codec->sema) != 0)
                                        ret = 10;
                                }
                                break;
                            default:
                                ret = DecoderWav_FireCallback(codec, msg, 5);
                                if (ret != 0) {
                                    ret = 10;
                                } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                    ret = 10;
                                } else {
                                    running = 0;
                                    codec->state = 4;
                                    if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                        ret = 10;
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}

void *DecoderWav_Thread(void *arg)
{
    int ret = 0;
    struct DecoderWav *codec = 0;
    void *msg = 0;
    short *samples = 0;

    codec = arg;
    if (codec == 0) {
        ret = 1;
    } else {
        if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
            ret = 10;
        } else {
            codec->threaded = 1;
            if (StarRec_PAL_SemaSignal(codec->started) != 0) {
                ret = 10;
            } else {
                samples = internStarRec_PAL_calloc(codec->config->frameSize, 1);
                if (samples == 0) {
                    ret = 5;
                } else {
                    while (codec->state != 5 && ret == 0) {
                        if (MsgQueue_ReceiveMsg(codec->queue, &msg) != 0) {
                            ret = 10;
                        } else if (codec->state == 4 || (codec->state == 3 && msg == 0)) {
                            if (codec->state == 4 && msg != 0)
                                DecoderWav_FireCallback(codec, &msg, 3);
                            if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                ret = 10;
                            } else {
                                ret = DecoderWav_Close(codec);
                                if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                    ret = 10;
                            }
                        } else if (msg != 0) {
                            ret = decode(codec, &msg, samples);
                        }
                    }
                }
            }
            if (StarRec_SRC_Write_close(&codec->src) != 0)
                ret = 10;
        }
        if (samples != 0)
            internStarRec_PAL_free(samples);
        codec->threaded = 0;
    }
    if (ret != 0 && codec != 0) {
        if (msg != 0)
            DecoderWav_FireCallback(codec, &msg, 5);
        else
            DecoderWav_FireCallback(codec, 0, 5);
    }
    return 0;
}
