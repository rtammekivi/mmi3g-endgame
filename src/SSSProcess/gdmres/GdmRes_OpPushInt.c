/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpPushInt(struct GdmRes *res, unsigned int op)
{
    int bank = op & 7;

    GdmRes_PushInt(res, GdmRes_GetInt(res, bank, GdmRes_ReadInt(res, (op >> 4) & 3)));
}
