/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strlen(const char *s);
int strtoi(const char *s, int len, int *value);
int StarRec_SRC_Write_close(void **src);
int StarRec_SRC_Write_open(void **src, struct CodecRates *rates);
int EncoderWav_SetParam(struct EncoderWav *codec, const char *name, const char *value) __asm__("FUN_080a0ddc");

extern char s_0815e84c[], s_0815e860[];

int EncoderWav_SetParam(struct EncoderWav *codec, const char *name, const char *value)
{
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (codec->rates == 0)
        ret = 1;
    else if (codec->src == 0 || codec->mutex == 0)
        ret = 1;
    else if (name == 0)
        ret = 1;
    else if (value == 0)
        ret = 1;
    else if (codec->threaded != 1 || StarRec_PAL_MutexWait(codec->mutex) != 0)
        ret = 8;
    else if (codec->state != CODEC_IDLE) {
        ret = 2;
        StarRec_PAL_MutexSignal(codec->mutex);
    } else {
        if (StarRec_PAL_strcmp(s_0815e84c, name) == 0) {
            int output = 0;
            int len = StarRec_PAL_strlen(value);

            if (len <= 3u)
                ret = 8;
            else if (strtoi(value, len, &output) != 1)
                ret = 8;
            else if (output <= 0)
                ret = 8;
            else {
                int old = codec->rates->output;

                if (output != old) {
                    codec->rates->output = output;
                    if (StarRec_SRC_Write_close(&codec->src) == 0) {
                        if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
                            ret = 8;
                            codec->rates->output = old;
                            StarRec_SRC_Write_open(&codec->src, codec->rates);
                        }
                    } else
                        ret = 8;
                }
            }
        } else if (StarRec_PAL_strcmp(s_0815e860, name) == 0) {
            int input = 0;
            int len = StarRec_PAL_strlen(value);

            if (len <= 3u)
                ret = 8;
            else if (strtoi(value, len, &input) != 1)
                ret = 8;
            else if (input <= 0)
                ret = 8;
            else {
                int old = codec->rates->input;

                if (input != old) {
                    codec->rates->input = input;
                    if (StarRec_SRC_Write_close(&codec->src) == 0) {
                        if (StarRec_SRC_Write_open(&codec->src, codec->rates) != 0) {
                            ret = 8;
                            codec->rates->input = old;
                            StarRec_SRC_Write_open(&codec->src, codec->rates);
                        }
                    } else
                        ret = 8;
                }
            }
        } else
            ret = 8;
        if (StarRec_PAL_MutexSignal(codec->mutex) != 0)
            ret = 8;
    }
    return ret;
}
