/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_0816532c[], s_08165330[], s_08165338[], s_0816533c[], s_08165344[], s_08165348[];

struct SvoxEngine {
    int f0;
    int f4;
    int f8[11];
    void *sema;
    void *ready;
    int count;
    int f64;
    void *mutex;
};

int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_strcmp(const char *a, const char *b);
int SVOX_AddExternalAudioDecoder(int system, int channel, const char *suffix, void *create, void *data);
int Svox_AddDecoder(struct SvoxEngine *svox, const char *name, void *create, void *data) __asm__("FUN_080e30f4");

static __inline__ int Svox_GetSuffix(const char *name, const char **suffix)
{
    int ret = 0;

    if (name == 0)
        ret = 1;
    else if (StarRec_PAL_strcmp(name, s_0816532c) == 0)
        *suffix = s_08165330;
    else if (StarRec_PAL_strcmp(name, s_08165338) == 0)
        *suffix = s_0816533c;
    else if (StarRec_PAL_strcmp(name, s_08165344) == 0)
        *suffix = s_08165348;
    else
        ret = 2;
    return ret;
}

int Svox_AddDecoder(struct SvoxEngine *svox, const char *name, void *create, void *data)
{
    int ret = 0;
    const char *suffix = 0;

    if (svox == 0 || create == 0 || data == 0)
        ret = 1;
    else {
        if (svox->count == 0) {
            if (StarRec_PAL_SemaInit(&svox->sema, 0) != 0 || StarRec_PAL_SemaInit(&svox->ready, 0) != 0
                || StarRec_PAL_MutexInit(&svox->mutex) != 0)
                ret = 1;
        }
        if (ret == 0) {
            ret = Svox_GetSuffix(name, &suffix);
            if (ret == 0) {
                if (SVOX_AddExternalAudioDecoder(svox->f0, svox->f4, suffix, create, data) != 0)
                    ret = 9;
                else
                    svox->count++;
            }
        }
    }
    return ret;
}
