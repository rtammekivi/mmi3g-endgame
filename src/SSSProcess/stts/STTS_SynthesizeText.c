/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_0816503c[], s_0816505c[], s_08165084[];

static inline int Utf8_Get(const char **in, unsigned int *out)
{
    unsigned int min;
    unsigned int mask;
    int n;
    char c;

    *out = 0;
    c = **in;
    if (c >= 0) {
        mask = 0x7f;
        n = 1;
        min = 0;
    } else if ((unsigned char)c < 0xe0) {
        mask = 0x1f;
        n = 2;
        min = 0x80;
    } else if ((unsigned char)c < 0xf0) {
        mask = 0x0f;
        n = 3;
        min = 0x800;
    } else {
        mask = 0x07;
        n = 4;
        min = 0x10000;
    }
    while (n-- != 0) {
        if (((unsigned char)**in & ~mask) != ((mask * 2) ^ 0xfe))
            return 0;
        *out <<= 6;
        *out += mask & *(*in)++;
        mask = 0x3f;
    }
    return *out >= min;
}

static inline struct Stts *STTS_GetAnsiBuffer(struct Stts *stts, int size)
{
    if (stts->ansiSize < size) {
        if (stts->ansi != 0) {
            internStarRec_PAL_free(stts->ansi);
            stts->ansi = 0;
        }
        stts->ansi = internStarRec_PAL_calloc(size, 1);
        stts->ansiSize = size;
    }
    return stts;
}

int STTS_SynthesizeText(const char *text, void *handle, struct Stts *stts, void *callback, void *arg)
{
    int len;
    int ret;
    int err;

    err = STTS_CheckHandle(handle, stts);
    if (err != 0)
        return 4;
    stts->f0[3] = (int)callback;
    stts->f0[2] = (int)arg;
    len = StarRec_PAL_strlen(text);
    if (len == 0)
        return 0;
    if (stts->type == 1 || stts->type == STTS_TYPE_SVOX) {
        if (STTS_ConvertText(stts, text, stts->converted) != 0) {
            STTS_Trace(s_0816503c);
        } else if (stts->converted->text != 0) {
            text = stts->converted->text;
        } else {
            return 1;
        }
    }
    if (stts->type == 1) {
        const char *in;
        unsigned int c;
        char *out;
        int i;

        struct Stts *s = STTS_GetAnsiBuffer(stts, len + 1);
        in = text;
        out = s->ansi;
        i = 0;
        while (*in != 0) {
            err = Utf8_Get(&in, &c);
            if (!err)
                return STTS_Trace(s_08165084);
            c = Text_ToAnsi(c);
            if (c > 0xff)
                c = ' ';
            out[i++] = c;
        }
        out[i] = 0;
        text = out;
    }
    if (stts->type != STTS_TYPE_SVOX)
        return STTS_Trace(s_0816505c);
    ret = Svox_SynthString(stts->svox, text);
    if (ret == 0) {
        if (StarRec_PAL_MutexWait(stts->mutex) != 0) {
            ret = 1;
        } else {
            if (stts->f32 == 1)
                ret = 5;
            if (StarRec_PAL_MutexSignal(stts->mutex) != 0)
                ret = 1;
        }
    }
    Svox_Finish(stts->svox);
    stts->f28 = 0;
    stts->f32 = 0;
    if (STTS_CheckHandle(handle, stts) != 0)
        return 4;
    return ret;
}
