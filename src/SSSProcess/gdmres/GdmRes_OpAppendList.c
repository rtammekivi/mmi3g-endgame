/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpAppendList(struct GdmRes *res)
{
    struct GdmResValue *b;
    struct GdmResValue *a;
    void **d;
    int len;
    int i;

    b = GdmRes_PopRef(res);
    a = GdmRes_PopRef(res);
    if (res->error != 0)
        return;
    if (!GDMRES_EMPTY(a) && !GDMRES_EMPTY(b)) {
        len = a->len;
        a = GdmRes_ResizeList(res, a, len + b->len);
        if (res->error != 0)
            return;
        d = a->u.values + len;
        for (i = 0; i < b->len; i++) {
            *d++ = b->u.values[i];
            if (b->type == 4)
                GdmRes_AddRef(b->u.values[i]);
        }
        GdmRes_Release(res, &b);
    } else if (!GDMRES_EMPTY(a) && GDMRES_EMPTY(b))
        ;
    else if (GDMRES_EMPTY(a) && !GDMRES_EMPTY(b))
        a = b;
    else
        a = res->empty;
    GdmRes_PushRef(res, a);
}
