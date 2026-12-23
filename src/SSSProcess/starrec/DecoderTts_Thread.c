/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

enum {
    TTS_TEXT,
    TTS_FILE,
    TTS_BINARY
};

struct DecoderTts {
    void *stts;
    void *queue;
    void *output;
    void *callback;
    void *callbackArg;
    int running;
    int flush;
    int direct;
    void *thread;
    void *mutex;
    void *textMutex;
    void *textSema;
    void *dataMutex;
    void *text;
    void *data;
    int f60;
    void *sema;
    int f68;
    unsigned int state;
    int kind;
    void *options;
    void *started;
    void *converter;
    struct CodecRates *rates;
    short *buffer;
    int f100[2];
    unsigned int available;
    unsigned int latency;
};

extern void *stts_engine __asm__("d_0817f9f0");

int StarRec_IoSeek(void *io, int offset, int whence);
int StarRec_IoTell(void *io, int *pos);
int StarRec_IoRead(void *io, void *data, unsigned int size, int *got);
int StarRec_SRC_Write_open(void **converter, struct CodecRates *rates);
int StarRec_SRC_Write_close(void **converter);
int StarRec_SRC_Write_process(void *converter, const short *samples, unsigned int count, unsigned int *produced);
int StarRec_SRC_Write_getData(void *converter, short *samples, unsigned int count, unsigned int *frames);
int StarRec_SRC_flushQueue(void *converter);
int MsgQueue_ReceiveMsg(void *queue, void **msg);
int Tts_FireCallback(struct DecoderTts *codec, void **data, int event) __asm__("FUN_080db2e4");
int SttsJob_Finish(struct DecoderTts *codec) __asm__("FUN_080db31c");
int SttsOutput_Close(struct DecoderTts *codec) __asm__("FUN_080db444");
void SttsOutput_Write(short *data, unsigned int size, void *output) __asm__("FUN_080db4f8");
void STTS_Nop(void) __asm__("FUN_080dd188");
int STTS_SynthesizeText(const char *text, void *engine, void *stts, void *callback, void *arg) __asm__("FUN_080defdc");
int STTS_SynthesizeFile(const char *path, void *options, void *engine, void *stts, void *callback, void *event,
    void *arg) __asm__("FUN_080df200");
int STTS_SynthToFile(const char *text, int size, void *engine, void *stts, void *callback, void *arg)
    __asm__("FUN_080df348");
void *DecoderTts_Thread(void *arg) __asm__("FUN_080db738");

static __inline__ int getDataSize(void *data, int *size)
{
    int ret = 0;

    if (data == 0)
        ret = 1;
    else if (StarRec_IoSeek(data, 0, 2) != 0 || StarRec_IoTell(data, size) != 0 || StarRec_IoSeek(data, 0, 0) != 0)
        ret = 10;
    return ret;
}

static __inline__ int flushLatency(struct DecoderTts *codec)
{
    short *samples = 0;
    unsigned int frames = 0;
    int ret = 0;
    unsigned int silent;
    int i;

    if (codec->converter == 0) {
        ret = 1;
    } else {
        samples = internStarRec_PAL_calloc(2, codec->latency);
        if (samples == 0) {
            ret = 5;
        } else if (StarRec_SRC_Write_getData(codec->converter, samples, codec->latency, &frames) != 0) {
            ret = 10;
        } else {
            silent = frames;
            for (i = frames - 1; i >= 0; i--) {
                if (samples[i] != 0) {
                    i++;
                    silent -= i;
                    i = 0;
                }
            }
            if (silent < frames) {
                codec->direct = 1;
                SttsOutput_Write(samples, (frames - silent) * 2, codec);
                codec->direct = 0;
            }
        }
        if (samples != 0)
            internStarRec_PAL_free(samples);
    }
    return ret;
}

static __inline__ int processText(struct DecoderTts *codec, void **data)
{
    int ret = 0;
    int size = 0;
    int got = 0;
    short silence[7] = {0};
    char *text;
    int length;

    if (codec == 0) {
        ret = 1;
    } else if (getDataSize(*data, &size) != 0) {
        ret = 10;
    } else {
        if (codec->kind == TTS_BINARY)
            length = size;
        else
            length = size + 1;
        text = internStarRec_PAL_calloc(1, length);
        if (text == 0) {
            ret = 5;
        } else if (StarRec_IoRead(*data, text, size, &got) != 0 || size != got || Tts_FireCallback(codec, data, 0) != 0) {
            ret = 10;
        } else if (codec->state != 4 && codec->state != 5) {
            if (StarRec_PAL_MutexWait(codec->dataMutex) != 0) {
                ret = 10;
            } else {
                if (codec->kind == TTS_TEXT) {
                    codec->flush = 1;
                    switch (STTS_SynthesizeText(text, stts_engine, codec->stts, SttsOutput_Write, codec)) {
                    case 0:
                        if (codec->latency != 0 && codec->available == codec->latency) {
                            if (flushLatency(codec) != 0)
                                ret = 10;
                        }
                        break;
                    case 1:
                    case 11:
                        Tts_FireCallback(codec, 0, 5);
                        break;
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                        ret = 10;
                        break;
                    case 5:
                        break;
                    default:
                        ret = 10;
                        break;
                    }
                    codec->flush = 0;
                    codec->latency = 0;
                    codec->available = 0;
                    SttsOutput_Write(silence, sizeof(silence), codec);
                    if (StarRec_SRC_flushQueue(codec->converter) != 0)
                        ret = 10;
                } else if (codec->kind == TTS_FILE) {
                    codec->flush = 1;
                    switch (STTS_SynthesizeFile(text, codec->options, stts_engine, codec->stts, SttsOutput_Write, STTS_Nop,
                                                codec)) {
                    case 0:
                    case 5:
                        break;
                    case 1:
                    case 11:
                        Tts_FireCallback(codec, 0, 5);
                        break;
                    default:
                        ret = 10;
                        break;
                    }
                    codec->flush = 0;
                    SttsOutput_Write(silence, sizeof(silence), codec);
                    if (StarRec_SRC_flushQueue(codec->converter) != 0)
                        ret = 10;
                    codec->available = 0;
                    codec->kind = TTS_TEXT;
                } else if (codec->kind == TTS_BINARY) {
                    codec->flush = 1;
                    switch (STTS_SynthToFile(text, length, stts_engine, codec->stts, SttsOutput_Write, codec)) {
                    case 0:
                    case 5:
                        break;
                    case 1:
                    case 11:
                        Tts_FireCallback(codec, 0, 5);
                        break;
                    default:
                        ret = 10;
                        break;
                    }
                    codec->flush = 0;
                    SttsOutput_Write(silence, sizeof(silence), codec);
                    if (StarRec_SRC_flushQueue(codec->converter) != 0)
                        ret = 10;
                    codec->available = 0;
                    codec->kind = TTS_TEXT;
                }
                if (StarRec_PAL_MutexSignal(codec->dataMutex) != 0)
                    ret = 10;
                if (ret == 0)
                    ret = SttsOutput_Close(codec);
            }
        }
        if (text != 0)
            internStarRec_PAL_free(text);
    }
    if (ret != 0) {
        if (codec != 0) {
            ret = Tts_FireCallback(codec, data, 5);
            if (ret != 0) {
                ret = 10;
            } else if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                ret = 10;
            } else {
                codec->state = 4;
                if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                    ret = 10;
            }
        }
    }
    return ret;
}

void *DecoderTts_Thread(void *arg)
{
    int ret = 0;
    struct DecoderTts *codec = 0;
    void *data = 0;
    short silence[7] = {0};

    codec = arg;
    if (codec == 0) {
        ret = 1;
    } else {
        if (StarRec_SRC_Write_open(&codec->converter, codec->rates) != 0) {
            ret = 10;
        } else {
            codec->flush = 0;
            codec->running = 1;
            if (StarRec_PAL_SemaSignal(codec->started) != 0) {
                ret = 10;
            } else {
                while (codec->state != 5 && ret == 0) {
                    data = 0;
                    if (MsgQueue_ReceiveMsg(codec->queue, &data) != 0) {
                        ret = 10;
                    } else if (codec->state == 4 || (codec->state == 3 && data == 0)) {
                        if (data != 0) {
                            if (Tts_FireCallback(codec, &data, 3) != 0)
                                ret = 10;
                            codec->flush = 1;
                        }
                        if (ret == 0) {
                            if (StarRec_PAL_MutexWait(codec->mutex) != 0) {
                                ret = 10;
                            } else {
                                if (SttsJob_Finish(codec) != 0) {
                                    ret = 10;
                                } else if (codec->flush == 1) {
                                    unsigned int produced = 0;
                                    unsigned int frames = 0;

                                    if (StarRec_SRC_Write_process(codec->converter, silence, 0, &produced) != 0)
                                        ret = 10;
                                    else if (StarRec_SRC_Write_getData(codec->converter, codec->buffer, produced, &frames) != 0)
                                        ret = 10;
                                    codec->flush = 0;
                                }
                                if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
                                    ret = 10;
                            }
                        }
                    } else if (data != 0) {
                        if (processText(codec, &data) != 0)
                            ret = 10;
                    }
                }
            }
            if (StarRec_SRC_Write_close(&codec->converter) != 0)
                ret = 10;
        }
        codec->running = 0;
    }
    if (ret != 0 && codec != 0) {
        if (data != 0)
            Tts_FireCallback(codec, &data, 5);
        else
            Tts_FireCallback(codec, 0, 5);
    }
    return 0;
}
