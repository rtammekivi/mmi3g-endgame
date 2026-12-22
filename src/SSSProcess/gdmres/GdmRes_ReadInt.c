/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_ReadInt(struct GdmRes *res, unsigned int size)
{
    switch (size) {
    case 0:
        return GdmRes_ReadInt8(res);
    case 1:
        return GdmRes_ReadInt16(res);
    case 2:
        return GdmRes_ReadInt32(res);
    }
    return 0;
}
