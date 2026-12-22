/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_ReadInt8(struct GdmRes *res)
{
    return *(*(const signed char **)&res->pc)++;
}
