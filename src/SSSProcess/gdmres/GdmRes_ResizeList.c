/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResValue *GdmRes_ResizeList(struct GdmRes *res, struct GdmResValue *value, int len)
{
    if (value != 0) {
        if (value->type == 0)
            goto resize;
        if (value->type == 3)
            goto resize;
        if (value->type == 4)
            goto resize;
    }
    return 0;
resize:
    return GdmRes_InsertList(res, value, value->len, len - value->len, value->type == 4);
}
