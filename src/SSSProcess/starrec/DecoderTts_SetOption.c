/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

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
    void *config;
    void *callback;
    void *callbackArg;
    int f80;
    void *started;
    void *src;
    struct CodecRates *rates;
    short *buffer;
    int f100;
    int f104;
    int f108[2];
};

void *memcpy(void *to, const void *from, unsigned int size);
void *memset(void *to, int c, unsigned int size);
int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int strtoi(const char *text, int size, int *value);
int StarRec_PAL_SemaWait(void *sema);
int STTS_Open(const char *voice, void *engine, void **stts) __asm__("FUN_080deb74");
int STTS_Release(void *engine, void *stts) __asm__("FUN_080dd3bc");
int STTS_SetCallback(void *engine, void *stts, void (*call)(char *text, void *arg), void *arg) __asm__("FUN_080df3e8");
int STTS_GetOptions(void *engine, void *stts, char *data, int size) __asm__("FUN_080ddf2c");
void STTS_FireText(char *text, void *callback) __asm__("FUN_080dcc70");
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexSignal(void *mutex);
int StarRec_PAL_MutexTryWait(void *mutex);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_sprintf(char *dst, const char *fmt, ...);
int StarRec_SRC_Write_open(void **src, struct CodecRates *rates);
int StarRec_SRC_Write_close(void **src);
int SttsOutput_Close(void *out) __asm__("FUN_080db444");
int DecoderTts_SetOption(struct DecoderTts *handle, const char *name, const char *value) __asm__("FUN_080dc37c");

extern void *d_0817f9f0;
extern int d_0817f9ec;
extern char s_08164a64[], s_08164a6c[], s_08164a80[], s_08164a90[], s_08164a98[], s_08164aac[], s_08164ac0[];
extern char s_08164ad4[], s_08164ae8[], s_08164afc[], s_08164b10[], s_08164b18[], s_08164848[];

static inline int DecoderTts_Request(struct DecoderTts *handle, const char *name, const char *value)
{
    struct DecoderTts *codec = handle;
    int ret = 0;
    char *text;

    if (codec == 0 || name == 0 || value == 0) {
        ret = 1;
    } else if (*name == 0 || *value == 0) {
        ret = 1;
    } else {
        text = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + StarRec_PAL_strlen(value) + 2, 1);
        if (text == 0) {
            ret = 5;
        } else {
            StarRec_PAL_sprintf(text, s_08164b18, name, value);
            if (StarRec_PAL_MutexWait(codec->stateMutex) != 0) {
                ret = 10;
            } else {
                codec->f52 = (int)text;
                text = 0;
                if (StarRec_PAL_MutexSignal(codec->stateMutex) != 0) {
                    ret = 10;
                } else {
                    switch (StarRec_PAL_MutexTryWait(codec->textMutex)) {
                    default:
                        ret = 10;
                        break;
                    case 0:
                        ret = SttsOutput_Close(codec);
                        if (ret != 0)
                            ret = 10;
                        if (StarRec_PAL_SemaWait(codec->sema) != 0)
                            ret = 10;
                        if (StarRec_PAL_MutexSignal(handle->textMutex) != 0)
                            ret = 10;
                        break;
                    case 1:
                        if (StarRec_PAL_SemaWait(codec->sema) != 0)
                            ret = 10;
                        break;
                    }
                }
            }
            if (ret != 0) {
                if (text != 0)
                    internStarRec_PAL_free(text);
            }
        }
    }
    return ret;
}

int DecoderTts_SetOption(struct DecoderTts *handle, const char *name, const char *value)
{
    int ret = 0;
    int request = 0;
    char text[512];
    struct DecoderTts *codec;

    memcpy(text, s_08164848, 11);
    memset(text + 11, 0, sizeof(text) - 11);
    codec = handle;

    if (handle == 0 || name == 0 || value == 0) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (handle->rates == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(handle->mutex) != 0) {
        ret = 10;
    } else {
        if (StarRec_PAL_strcmp(s_08164a64, name) == 0) {
            if (codec->callback != 0) {
                ret = 2;
            } else if (*value == 0) {
                if (codec->stts != 0) {
                    if (STTS_Release(d_0817f9f0, codec->stts) != 0) {
                        ret = 10;
                    } else {
                        codec->stts = 0;
                        d_0817f9ec--;
                    }
                }
            } else if (codec->stts == 0) {
                switch (STTS_Open(value, d_0817f9f0, &codec->stts)) {
                case 0:
                    d_0817f9ec++;
                    if (STTS_SetCallback(d_0817f9f0, codec->stts, STTS_FireText, codec) != 0) {
                        ret = 10;
                    } else if (STTS_GetOptions(d_0817f9f0, codec->stts, text, sizeof(text)) != 0) {
                        ret = 10;
                    } else {
                        int input = codec->rates->input;
                        int n = StarRec_PAL_strlen(s_08164848);

                        if (StarRec_PAL_strncmp(text, s_08164848, n) == 0 && text[n] == '=') {
                            n++;
                            if (strtoi(text + n, StarRec_PAL_strlen(text + n), &codec->rates->input) != 1) {
                                ret = 10;
                            } else if (StarRec_SRC_Write_close(&codec->src) != 0) {
                                ret = 10;
                            } else {
                                codec->src = 0;
                                if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
                                    ret = 10;
                                    codec->rates->input = input;
                                    StarRec_SRC_Write_open(&codec->src, codec->rates);
                                }
                            }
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
            } else {
                request = 1;
            }
        } else if (StarRec_PAL_strcmp(s_08164a6c, name) == 0) {
            if (codec->callback != 0) {
                ret = 2;
            } else {
                int rate = 0;
                unsigned int len = StarRec_PAL_strlen(value);

                if (len > 3 && strtoi(value, len, &rate) == 1 && rate > 0) {
                    int output = codec->rates->output;

                    if (rate != output) {
                        codec->rates->output = rate;
                        if (StarRec_SRC_Write_close(&codec->src) != 0) {
                            ret = 10;
                        } else if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
                            ret = 10;
                            codec->rates->output = output;
                            StarRec_SRC_Write_open(&codec->src, codec->rates);
                        }
                    }
                } else {
                    ret = 10;
                }
            }
        } else if (StarRec_PAL_strcmp(s_08164a80, name) == 0) {
            if (codec->callback != 0) {
                ret = 2;
            } else {
                int scrap = 0;

                if (strtoi(value, StarRec_PAL_strlen(value), &scrap) == 1 && scrap > 0)
                    codec->f108[1] = (unsigned int)(scrap * codec->rates->output) / 1000;
                else
                    ret = 10;
            }
        } else if (codec->stts == 0) {
            ret = 10;
        } else if (StarRec_PAL_strcmp(s_08164a90, name) == 0) {
            if (StarRec_PAL_strcmp(s_08164a98, value) == 0) {
                codec->callbackArg = (void *)2;
            } else {
                if (StarRec_PAL_strcmp(s_08164aac, value) == 0)
                    codec->f80 = 0;
                else if (StarRec_PAL_strcmp(s_08164ac0, value) == 0)
                    codec->f80 = 1;
                else if (StarRec_PAL_strcmp(s_08164ad4, value) == 0)
                    codec->f80 = 2;
                else if (StarRec_PAL_strcmp(s_08164ae8, value) == 0)
                    codec->f80 = 3;
                else if (StarRec_PAL_strcmp(s_08164afc, value) == 0)
                    codec->f80 = 4;
                else
                    ret = 1;
                if (ret == 0)
                    codec->callbackArg = (void *)1;
            }
        } else if (StarRec_PAL_strcmp(s_08164b10, name) == 0) {
            if (codec->callback != 0)
                ret = 2;
            else
                codec->callbackArg = 0;
        } else {
            request = 1;
        }
        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
            ret = 10;
        else if ((request == 1) & (ret == 0)) {
            ret = DecoderTts_Request(codec, name, value);
            if (ret != 0)
                ret = 10;
        }
    }
    return ret;
}
