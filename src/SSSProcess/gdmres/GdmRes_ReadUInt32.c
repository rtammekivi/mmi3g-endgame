/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_ReadUInt32(struct GdmRes *res)
{
    const unsigned char *p = res->pc;
    int value = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];

    res->pc = p + 4;
    return value;
}
