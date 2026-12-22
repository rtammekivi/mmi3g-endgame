/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

union GdmResSlot *GdmRes_Reserve(struct GdmRes *res, int count)
{
    union GdmResSlot *base = res->stack + res->sp;
    int i;

    for (i = 0; i < count; i++) {
        GdmRes_PushInt(res, 0);
        if (res->error != 0)
            return 0;
    }
    return base;
}
