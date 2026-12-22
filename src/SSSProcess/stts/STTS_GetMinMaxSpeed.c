/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164c64[];

int STTS_GetMinMaxSpeed(struct Stts *stts, int *min, int *max)
{
    if (stts == 0)
        return 4;
    if (stts->type == STTS_TYPE_SVOX) {
        *min = 20;
        *max = 500;
        return 0;
    }
    return STTS_Trace(s_08164c64);
}

