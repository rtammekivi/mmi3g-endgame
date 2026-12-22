/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164c18[];

int STTS_GetVolume(struct Stts *stts, int *value)
{
    if (stts == 0)
        return 4;
    if (stts->type == STTS_TYPE_SVOX)
    {
        if (Svox_GetVolume(stts->svox, value) == 0)
            return 0;
        return 1;
    }
    return STTS_Trace(s_08164c18);
}

