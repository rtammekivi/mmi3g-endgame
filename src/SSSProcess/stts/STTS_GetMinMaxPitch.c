/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164c90[];

int STTS_GetMinMaxPitch(struct Stts *stts, int *min, int *max)
{
    if (stts == 0)
        return 4;
    if (stts->type == STTS_TYPE_SVOX) {
        *min = 50;
        *max = 200;
        return 0;
    }
    return STTS_Trace(s_08164c90);
}

