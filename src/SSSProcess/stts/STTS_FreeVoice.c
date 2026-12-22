/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164b64[];

int SttsItem_Remove(struct SttsItem *item, const char *name) __asm__("FUN_080df5f4");
int STTS_FreeVoice(struct SttsEngine *engine, int type) __asm__("FUN_080dd1c8");

int STTS_FreeVoice(struct SttsEngine *engine, int type)
{
    int ret = 0;

    if (STTS_CheckEngine(engine) != 0)
        ret = 3;
    else if (StarRec_PAL_MutexWait(engine->mutex) != 0)
        ret = 1;
    else {
        switch (type) {
        case -1:
            break;
        case 2:
            if (engine->svox != 0) {
                SttsItem_Remove(engine->item, s_08164b64);
                Svox_Free(engine->item, &engine->svox);
            }
            break;
        default:
            ret = 2;
            break;
        }
        if (StarRec_PAL_MutexSignal(engine->mutex) != 0)
            ret = 1;
    }
    return ret;
}
