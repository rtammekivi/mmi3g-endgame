/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

extern char s_0815e890[];

struct SampleFormat {
    int f0[2];
    int rate;
};

struct DecoderAnsInstance {
    int f0[4];
    int mode;
    int f20[3];
    void *mutex;
    int f36[2];
    int running;
    int f48;
    void *converter;
    struct SampleFormat *format;
};

int strtoi(const char *s, int len, int *value);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strlen(const char *s);
int StarRec_SRC_Write_open(void **converter, struct SampleFormat *format);
int StarRec_SRC_Write_close(void **converter);
int DecoderAns_SetParam(struct DecoderAnsInstance *codec, const char *name, const char *value) __asm__("FUN_080a1d44");

int DecoderAns_SetParam(struct DecoderAnsInstance *codec, const char *name, const char *value)
{
    int ret = 0;

    if (codec == 0 || codec->format == 0 || codec->converter == 0 || codec->mutex == 0)
        ret = 1;
    else if (name == 0)
        ret = 1;
    else if (value == 0)
        ret = 1;
    else if (codec->mode != 1 || StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 10;
    else if (codec->running != 0) {
        ret = 2;
        StarRec_PAL_MutexSignal(codec->mutex);
    } else {
        if (StarRec_PAL_strcmp(s_0815e890, name) == 0) {
            int rate = 0;
            int len = StarRec_PAL_strlen(value);

            if (len > 3u && strtoi(value, len, &rate) == 1 && rate > 0) {
                int old = codec->format->rate;

                if (rate != old) {
                    codec->format->rate = rate;
                    if (StarRec_SRC_Write_close(&codec->converter) == 0) {
                        if (StarRec_SRC_Write_open(&codec->converter, codec->format) != 0) {
                            ret = 10;
                            codec->format->rate = old;
                            StarRec_SRC_Write_open(&codec->converter, codec->format);
                        }
                    } else
                        ret = 10;
                }
            } else
                ret = 10;
        } else
            ret = 10;
        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
            ret = 10;
    }
    return ret;
}
