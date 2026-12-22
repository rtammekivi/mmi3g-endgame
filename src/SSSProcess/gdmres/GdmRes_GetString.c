/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

unichar *GdmRes_GetString(struct GdmRes *res, int no, int *len)
{
    unichar *p = res->code->strings;

    while (no-- != 0)
        p += *p + 2;
    if (len != 0)
        *len = *p++;
    return p;
}
