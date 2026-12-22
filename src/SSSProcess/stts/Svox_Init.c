/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct SvoxLib {
    void *f0[2];
    void *mutex;
    void *channels;
    void *decoderMutex;
    void *decoders;
    int f24;
    void *f28;
};

int StarRec_LL_init(void **list);
int SVOX_Initialize(const char *dir, void *lib);
int Svox_Init(struct DynString *dir, struct SttsConfig *config, struct SvoxLib **out) __asm__("FUN_080e2a38");
int Svox_FreeLib(struct SttsConfig *config, struct SvoxLib **lib) __asm__("FUN_080e27e8");

int Svox_Init(struct DynString *dir, struct SttsConfig *config, struct SvoxLib **out)
{
    int ret = 0;
    struct SvoxLib *lib = 0;

    if (out == 0 || dir == 0 || config == 0) {
        ret = 1;
    } else {
        *out = 0;
        lib = internStarRec_PAL_calloc(1, sizeof(*lib));
        if (lib == 0) {
            ret = 11;
        } else {
            lib->f24 = 0;
            if (StarRec_PAL_MutexInit(&lib->mutex) != 0)
                ret = 1;
            else if (StarRec_PAL_MutexInit(&lib->decoderMutex) != 0)
                ret = 1;
            else if (StarRec_PAL_MutexInit(&lib->f28) != 0)
                ret = 1;
            else if (StarRec_LL_init(&lib->channels) != 0)
                ret = 1;
            else if (StarRec_LL_init(&lib->decoders) != 0)
                ret = 1;
            if (ret == 0) {
                if (SttsConfig_GetLicenseDir(config, dir) != 0)
                    ret = 1;
                else if (SVOX_Initialize(dir->text, lib) != 0)
                    ret = 9;
            }
            if (ret != 0)
                Svox_FreeLib(config, &lib);
            else
                *out = lib;
        }
    }
    return ret;
}
