/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpPopInt(struct GdmRes *res, unsigned int op)
{
    int bank = op & 7;
    int no = GdmRes_ReadInt(res, (op >> 4) & 3);

    GdmRes_SetInt(res, bank, no, GdmRes_PopInt(res));
}
