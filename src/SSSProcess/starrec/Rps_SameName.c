/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern char s_08179f5c[], s_08179f60[];

int Rps_SameName(const char *a, const char *b)
{
    if (!Rps_IsName(a))
        a = s_08179f5c;
    if (!Rps_IsName(b))
        b = s_08179f60;
    return StarRec_PAL_strcmp(a, b) == 0;
}
