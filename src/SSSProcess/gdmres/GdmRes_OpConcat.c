/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpConcat(struct GdmRes *res)
{
    struct GdmResValue *b;
    struct GdmResValue *a;
    const unichar *s;
    unichar *d;
    int la;
    int lb;
    int i;

    b = GdmRes_PopRef(res);
    a = GdmRes_PopRef(res);
    if (!GDMRES_EMPTY(a) && !GDMRES_EMPTY(b)) {
        la = 0;
        for (s = a->u.str; *s != 0; s++)
            la++;
        lb = 0;
        for (s = b->u.str; *s != 0; s++)
            lb++;
        a = GdmRes_ResizeString(res, a, la + lb);
        if (res->error != 0)
            return;
        d = a->u.str + la;
        for (i = 0; i < lb; i++)
            *d++ = b->u.str[i];
        GdmRes_Release(res, &b);
    } else if (!GDMRES_EMPTY(a) && GDMRES_EMPTY(b))
        ;
    else if (GDMRES_EMPTY(a) && !GDMRES_EMPTY(b))
        a = b;
    else
        a = res->empty;
    GdmRes_PushRef(res, a);
}
