/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

struct TtsCodecConfig {
    const char *name;
    const char *voice;
    int queueSize;
    int type;
};

struct DecoderTts {
    void *stts;
    void *queue;
    int f8[3];
    int threaded;
    int f24[2];
    void *thread;
    void *mutex;
    void *stateMutex;
    void *sema;
    void *textMutex;
    int f52;
    char *text;
    enum CodecState state;
    void *done;
    struct TtsCodecConfig *config;
    void *callback;
    void *callbackArg;
    int f80;
    void *started;
    int f88;
    struct CodecRates *rates;
    short *buffer;
    int f100;
    int f104;
    int f108[2];
};

void *memcpy(void *to, const void *from, unsigned int size);
void *memset(void *to, int c, unsigned int size);
void *StarRec_SRC_AddrOfMedFilterParamSet(void);
int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int strtoi(const char *text, int size, int *value);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_SemaDeInit(void **sema);
int StarRec_PAL_SemaWait(void *sema);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadDeInit(void **thread);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *arg), void *arg);
int MsgQueue_Init(void *queue, int size);
int MsgQueue_DeInit(void *queue);
int STTS_CreateEngine(const char *name, int type, void **engine) __asm__("FUN_080dd6ac");
int STTS_FreeEngine(void *engine) __asm__("FUN_080dd5cc");
int STTS_Open(const char *voice, void *engine, void **stts) __asm__("FUN_080deb74");
int STTS_Release(void *engine, void *stts) __asm__("FUN_080dd3bc");
int STTS_SetCallback(void *engine, void *stts, void (*call)(char *text, void *arg), void *arg) __asm__("FUN_080df3e8");
int STTS_GetOptions(void *engine, void *stts, char *data, int size) __asm__("FUN_080ddf2c");
void STTS_FireText(char *text, void *callback) __asm__("FUN_080dcc70");
void *DecoderTts_Thread(void *arg) __asm__("FUN_080db738");
int DecoderTts_Create(struct DecoderTts **out, struct TtsCodecConfig *config) __asm__("FUN_080dbc5c");

extern void *d_0817f9f0;
extern int d_0817f9ec;
extern char s_08164848[], s_08164a48[];

int DecoderTts_Create(struct DecoderTts **out, struct TtsCodecConfig *config)
{
    struct DecoderTts *codec = 0;
    int ret = 0;
    char text[512];
    struct CodecRates *rates;
    int err;
    int n;

    memcpy(text, s_08164848, 11);
    memset(text + 11, 0, sizeof(text) - 11);
    if (out == 0 || config == 0) {
        ret = 1;
    } else {
        codec = internStarRec_PAL_calloc(1, sizeof(*codec));
        if (codec == 0) {
            ret = 5;
        } else {
            codec->config = config;
            codec->callback = 0;
            codec->callbackArg = 0;
            codec->threaded = 0;
            codec->state = CODEC_IDLE;
            codec->f104 = 0;
            codec->text = internStarRec_PAL_calloc(512, 1);
            codec->f88 = codec == 0;
            rates = internStarRec_PAL_calloc(1, sizeof(*rates));
            codec->rates = rates;
            if (rates == 0) {
                ret = 5;
            } else {
                rates->f0 = 0;
                rates->input = 11025;
                rates->output = 22050;
                rates->f16 = 0x100;
                rates->f20 = 0x100;
                rates->f12 = 0x10000;
                rates->f24 = 2;
                rates->filter = StarRec_SRC_AddrOfMedFilterParamSet();
                codec->rates->f28 = -1;
                codec->buffer = internStarRec_PAL_calloc(0x600, sizeof(short));
                if (codec->buffer == 0) {
                    ret = 5;
                } else {
                    if (d_0817f9f0 == 0) {
                        err = STTS_CreateEngine(codec->config->name, codec->config->type, &d_0817f9f0);
                        if (err != 0)
                            ret = err == 7 ? 3 : 10;
                    }
                    if (ret == 0) {
                        if (codec->config->voice != 0 && codec->config->voice[0] != 0) {
                            switch (STTS_Open(codec->config->voice, d_0817f9f0, &codec->stts)) {
                            case 0:
                                d_0817f9ec++;
                                if (STTS_SetCallback(d_0817f9f0, codec->stts, STTS_FireText, codec) != 0) {
                                    ret = 10;
                                } else if (STTS_GetOptions(d_0817f9f0, codec->stts, text, sizeof(text)) != 0) {
                                    ret = 10;
                                } else {
                                    n = StarRec_PAL_strlen(s_08164848);
                                    if (StarRec_PAL_strncmp(text, s_08164848, n) == 0 && text[n] == '=') {
                                        n++;
                                        if (strtoi(text + n, StarRec_PAL_strlen(text + n),
                                                   &codec->rates->input) != 1)
                                            ret = 10;
                                    } else {
                                        ret = 10;
                                    }
                                }
                                break;
                            case 6:
                            case 7:
                                ret = 3;
                                break;
                            case 9:
                                ret = 4;
                                break;
                            default:
                                ret = 10;
                                break;
                            }
                        }
                        if (ret == 0) {
                            if (StarRec_PAL_MutexInit(&codec->mutex) != 0
                                || StarRec_PAL_MutexInit(&codec->stateMutex) != 0
                                || StarRec_PAL_SemaInit(&codec->started, 0) != 0
                                || StarRec_PAL_SemaInit(&codec->sema, 0) != 0
                                || StarRec_PAL_MutexInit(&codec->textMutex) != 0
                                || StarRec_PAL_SemaInit(&codec->done, 0) != 0
                                || MsgQueue_Init(&codec->queue, codec->config->queueSize) != 0
                                || StarRec_PAL_ThreadInit(&codec->thread, s_08164a48, 3) != 0
                                || StarRec_PAL_ThreadCreate(codec->thread, DecoderTts_Thread, codec) != 0
                                || StarRec_PAL_SemaWait(codec->started) != 0 || codec->threaded != 1)
                                ret = 10;
                            else
                                *out = codec;
                        }
                    }
                }
            }
        }
    }
    if (ret != 0) {
        if (codec != 0) {
            if (codec->text != 0)
                internStarRec_PAL_free(codec->text);
            if (d_0817f9f0 != 0) {
                if (codec->stts != 0) {
                    STTS_Release(d_0817f9f0, codec->stts);
                    d_0817f9ec--;
                }
                if (d_0817f9ec == 0) {
                    STTS_FreeEngine(d_0817f9f0);
                    d_0817f9f0 = 0;
                }
            }
            if (codec->mutex != 0)
                StarRec_PAL_MutexDeInit(&codec->mutex);
            if (codec->stateMutex != 0)
                StarRec_PAL_MutexDeInit(&codec->stateMutex);
            if (codec->sema != 0)
                StarRec_PAL_SemaDeInit(&codec->sema);
            if (codec->textMutex != 0)
                StarRec_PAL_MutexDeInit(&codec->textMutex);
            if (codec->done != 0)
                StarRec_PAL_SemaDeInit(&codec->done);
            if (codec->queue != 0)
                MsgQueue_DeInit(&codec->queue);
            if (codec->thread != 0)
                StarRec_PAL_ThreadDeInit(&codec->thread);
            if (codec->buffer != 0) {
                internStarRec_PAL_free(codec->buffer);
                codec->buffer = 0;
            }
            if (codec->rates != 0) {
                internStarRec_PAL_free(codec->rates);
                codec->rates = 0;
            }
            internStarRec_PAL_free(codec);
            if (out != 0)
                *out = 0;
        }
    }
    return ret;
}
