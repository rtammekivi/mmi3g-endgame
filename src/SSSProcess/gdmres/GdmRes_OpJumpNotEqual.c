/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpJumpNotEqual(struct GdmRes *res, unsigned int op)
{
    int value = GdmRes_ReadInt(res, (op >> 4) & 3);
    int offset = GdmRes_ReadInt(res, (op >> 6) & 3);

    if (value != GdmRes_TopInt(res, 0))
        res->pc += offset;
}
