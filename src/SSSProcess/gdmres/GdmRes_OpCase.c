/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_OpCase(struct GdmRes *res, unsigned int op)
{
    int value = GdmRes_ReadInt(res, (op >> 4) & 3);
    int target;

    switch ((op >> 6) & 3) {
    case 0:
        target = GdmRes_ReadUInt8(res);
        break;
    case 1:
        target = GdmRes_ReadUInt16(res);
        break;
    case 2:
        target = GdmRes_ReadUInt32(res);
        break;
    default:
        target = 0;
        break;
    }
    if (value == GdmRes_TopInt(res, 0)) {
        res->target = target;
        return 1;
    }
    return 0;
}
