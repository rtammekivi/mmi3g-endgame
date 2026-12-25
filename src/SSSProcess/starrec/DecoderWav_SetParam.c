/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "codecs.h"

int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strlen(const char *s);
int strtoi(const char *s, int len, int *value);
int StarRec_SRC_Write_close(void **src);
int StarRec_SRC_Write_open(void **src, struct CodecRates *rates);
int DecoderWav_SetParam(struct DecoderWav *codec, const char *name, const char *value) __asm__("FUN_0809fde4");

extern char s_0815e804[], s_0815e818[], s_0815e820[];

int DecoderWav_SetParam(struct DecoderWav *codec, const char *name, const char *value)
{
    struct DecoderWav *self = codec;
    int ret = 0;

    if (codec == 0)
        ret = 1;
    else if (name == 0)
        ret = 1;
    else if (*name == 0)
        ret = 1;
    else if (value == 0)
        ret = 1;
    else if (*value == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(self->mutex) != 0)
        ret = 10;
    else {
        if (self->state != CODEC_IDLE) {
            ret = 2;
        } else if (StarRec_PAL_strcmp(s_0815e804, name) == 0) {
            int rate = 0;
            int len = StarRec_PAL_strlen(value);

            if (len > 3u && strtoi(value, len, &rate) == 1 && rate > 0) {
                int old = self->rates->output;

                if (rate != old) {
                    self->rates->output = rate;
                    if (StarRec_SRC_Write_close(&self->src) == 0) {
                        if (StarRec_SRC_Write_open(&self->src, self->rates) != 0) {
                            ret = 10;
                            self->rates->output = old;
                            StarRec_SRC_Write_open(&self->src, self->rates);
                        }
                    } else {
                        ret = 10;
                    }
                }
            } else {
                ret = 10;
            }
        } else if (StarRec_PAL_strcmp(s_0815e818, name) != 0) {
            ret = 10;
        } else if (StarRec_PAL_strcmp(s_0815e820, value) != 0) {
            ret = 10;
        } else {
            self->header = 0;
        }
        if (StarRec_PAL_MutexSignal(self->mutex) != 0)
            ret = 10;
    }
    return ret;
}
