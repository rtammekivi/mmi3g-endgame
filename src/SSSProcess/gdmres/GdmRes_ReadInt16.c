/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_ReadInt16(struct GdmRes *res)
{
    const unsigned char *p = res->pc;
    int value = ((signed char)p[0] << 8) | p[1];

    res->pc = p + 2;
    return value;
}
