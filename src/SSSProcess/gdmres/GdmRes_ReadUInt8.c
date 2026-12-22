/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_ReadUInt8(struct GdmRes *res)
{
    return *res->pc++;
}
