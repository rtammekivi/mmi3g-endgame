/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpLoopEnd(struct GdmRes *res, int offset)
{
    int value = GdmRes_PopInt(res);
    int limit = GdmRes_TopInt(res, 0);

    if (GdmRes_TopInt(res, 1) >= 0) {
        if (value > limit)
            res->pc += offset;
    } else {
        if (value < limit)
            res->pc += offset;
    }
}
