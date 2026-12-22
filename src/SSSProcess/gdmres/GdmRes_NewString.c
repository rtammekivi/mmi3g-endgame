/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResValue *GdmRes_NewString(struct GdmRes *res, int len)
{
    struct GdmResValue *value;

    if (len <= 0)
        return res->empty;
    value = GdmRes_NewValue(res);
    if (res->error != 0)
        return 0;
    value->type = 2;
    value->len = len;
    value->u.str = GdmResHeap_Alloc(res->heap, len * sizeof(unichar) + sizeof(unichar), value);
    if (value->u.str == 0) {
        res->error = 1;
        return 0;
    }
    return value;
}
