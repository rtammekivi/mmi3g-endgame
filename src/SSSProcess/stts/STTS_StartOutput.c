/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_StartOutput(struct Stts *stts)
{
    int ret = 0;
    struct Svox *svox;

    if (stts == 0) {
        ret = 1;
    } else {
        svox = stts->svox;
        if (StarRec_PAL_MutexWait((void *)svox->playMutex) != 0) {
            ret = 1;
        } else {
            if (svox->playing == 0) {
                if (SAIPSrc_Start(stts->f1112[1], stts->f1112[2]) != 0)
                    ret = 1;
                svox->playing = 1;
            }
            if (StarRec_PAL_MutexSignal((void *)svox->playMutex) != 0)
                ret = 1;
        }
    }
    return ret;
}
