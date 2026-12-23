/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct SvoxEngine {
    void *system;
    int f4[3];
    void *mutex;
    void *list;
    int count;
};

int SVOX_CloseEngine(void *system, struct Svox *svox);

int Svox_Close(void *engine, struct Svox **svox)
{
    int ret = 0;
    int err;

    if (svox == 0 || engine == 0) {
        ret = 1;
    } else if (*svox != 0) {
        if (StarRec_PAL_MutexWait(((struct SvoxEngine *)engine)->mutex) != 0) {
            ret = 1;
        } else {
            err = StarRec_LL_remove(((struct SvoxEngine *)engine)->list, *svox);
            if (err != 0) {
                if (err != 3)
                    ret = 1;
            } else {
                ((struct SvoxEngine *)engine)->count--;
            }
            if (StarRec_PAL_MutexSignal(((struct SvoxEngine *)engine)->mutex) != 0)
                ret = 1;
        }
        if ((*svox)->engine != 0) {
            if ((*svox)->channel != 0) {
                if (SVOX_CloseChannel((*svox)->engine, &(*svox)->channel) != 0)
                    ret = 1;
                (*svox)->state = 0;
            }
            if ((*svox)->decoder != 0 && SVOX_CloseChannel((*svox)->engine, &(*svox)->decoder) != 0)
                ret = 1;
            if (SVOX_CloseEngine(((struct SvoxEngine *)engine)->system, *svox) != 0) {
                ret = 1;
                (*svox)->state = 0;
            }
        }
        if ((*svox)->item != 0) {
            internStarRec_PAL_free((*svox)->item);
            (*svox)->item = 0;
        }
        if ((*svox)->f44 != 0 && dynstring_deInit((struct DynString **)&(*svox)->f44) != 0)
            ret = 1;
        if ((*svox)->name != 0 && dynstring_deInit(&(*svox)->name) != 0)
            ret = 1;
        if ((*svox)->f52[0] != 0 && StarRec_PAL_SemaDeInit((void **)&(*svox)->f52[0]) != 0)
            ret = 1;
        if ((*svox)->f52[1] != 0 && StarRec_PAL_SemaDeInit((void **)&(*svox)->f52[1]) != 0)
            ret = 1;
        if ((*svox)->playMutex != 0 && StarRec_PAL_MutexDeInit((void **)&(*svox)->playMutex) != 0)
            ret = 1;
        if ((*svox)->text != 0) {
            internStarRec_PAL_free((*svox)->text);
            (*svox)->text = 0;
        }
        if ((*svox)->playItem != 0 && Player_Release((struct Player *)engine, &(*svox)->playItem) != 0)
            ret = 1;
        if ((*svox)->mutex != 0 && StarRec_PAL_MutexDeInit(&(*svox)->mutex) != 0)
            ret = 1;
        if ((*svox)->decoderMutex != 0 && StarRec_PAL_MutexDeInit(&(*svox)->decoderMutex) != 0)
            ret = 1;
        internStarRec_PAL_free(*svox);
        *svox = 0;
    }
    return ret;
}
