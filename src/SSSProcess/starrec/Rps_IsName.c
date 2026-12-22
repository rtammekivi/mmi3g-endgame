/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int Rps_IsName(const char *name)
{
    int plain;
    int some;

    if (name == 0)
        return 0;
    plain = StarRec_PAL_strchr(name, ' ') == 0;
    some = StarRec_PAL_strlen(name) != 0;
    return plain && some;
}
