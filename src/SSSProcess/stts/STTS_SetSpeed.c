/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164b84[];

int STTS_SetSpeed(struct Stts *stts, int value)
{
    if (stts->type == STTS_TYPE_SVOX) {
        STTS_Clamp(&value, 20, 500);
        return Svox_SetSpeed(stts->svox, value);
    }
    return STTS_Trace(s_08164b84);
}

