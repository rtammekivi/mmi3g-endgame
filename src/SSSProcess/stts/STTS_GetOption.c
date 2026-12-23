/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct SttsTextOut {
    struct Stts *stts;
    int f4[8];
    void *mutex;
    void *requestMutex;
    void *sema;
    void *busy;
    int f52;
    char *text;
    int pending;
    int f64[2];
    int active;
    int f76[6];
    void *preproc;
    int preprocBusy;
};

extern char s_08164b20[], s_08164b2c[];

int StarRec_PAL_MutexTryWait(void *mutex);
int StarRec_PAL_SemaWait(void *sema);
int STTS_GetOption(struct SttsTextOut *out, const char *name, char *value, unsigned int *size) __asm__("FUN_080dc898");

int STTS_GetOption(struct SttsTextOut *handle, const char *name, char *value, unsigned int *size)
{
    unsigned int n;
    unsigned int len;
    int ret = 0;
    struct SttsTextOut *out = handle;
    unsigned int i = 0;
    int done = 0;

    if (out == 0 || name == 0 || size == 0) {
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(out->mutex) != 0) {
            ret = 10;
            out->preprocBusy = 0;
        } else {
            if (StarRec_PAL_strcmp(s_08164b20, name) == 0) {
                done = 1;
                out->preprocBusy = 1;
                if (*(struct Stts *volatile *)&out->stts == 0) {
                    ret = 2;
                    out->preprocBusy = 0;
                } else if (out->active != 0) {
                    ret = 2;
                    out->preprocBusy = 0;
                } else if (value == 0) {
                    ret = 1;
                    out->preprocBusy = 0;
                } else if (*size == 0) {
                    if (out->preproc != 0) {
                        ret = 10;
                        out->preprocBusy = 0;
                    } else if (STTS_SynthToBuffer(value, d_0817f9f0, out->stts, &out->preproc, (int)size) != 0) {
                        ret = 10;
                        out->preprocBusy = 0;
                    }
                } else if (StarRec_PAL_memcpy(value, out->preproc, *size) == 0) {
                    ret = 10;
                    out->preprocBusy = 0;
                } else {
                    out->preproc = 0;
                    out->preprocBusy = 0;
                }
            }
            if (StarRec_PAL_MutexSignal(out->mutex) != 0)
                ret = 10;
        }
        if (!done) {
            if ((value == 0 && *size != 0) || (value != 0 && *size == 0)) {
                ret = 1;
            } else if (StarRec_PAL_MutexWait(out->requestMutex) != 0) {
                ret = 10;
            } else {
                StarRec_PAL_memset(out->text, 0, 512);
                StarRec_PAL_sprintf(out->text, s_08164b2c, name);
                out->pending = 1;
                if (StarRec_PAL_MutexSignal(out->requestMutex) != 0) {
                    ret = 10;
                } else {
                    switch (StarRec_PAL_MutexTryWait(out->busy)) {
                    default:
                        ret = 10;
                        break;
                    case 0:
                        ret = SttsOutput_Close((struct SttsOutput *)out);
                        if (ret != 0)
                            ret = 10;
                        if (StarRec_PAL_SemaWait(out->sema) != 0)
                            ret = 10;
                        if (StarRec_PAL_MutexSignal(out->busy) != 0)
                            ret = 10;
                        break;
                    case 1:
                        if (StarRec_PAL_SemaWait(out->sema) != 0)
                            ret = 10;
                        break;
                    }
                }
            }
            if (ret == 0) {
                n = StarRec_PAL_strlen(out->text);
                i = 0;
                while (i < n && ret == 0) {
                    if (out->text[i] == '=') {
                        do {
                            i++;
                        } while (out->text[i] == ' ');
                        len = n - i;
                        if (*size == 0) {
                            *size = len + 1;
                            i = n;
                        } else if (*size < len + 1) {
                            ret = 10;
                        } else {
                            StarRec_PAL_strncpy(value, out->text + i, len);
                            i = n;
                        }
                    }
                    i++;
                }
            }
        }
    }
    return ret;
}
