/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpCompare(struct GdmRes *res, int op)
{
    struct GdmResValue *a;
    struct GdmResValue *b;
    const unichar *s;
    const unichar *t;
    int equal;

    b = GdmRes_PopRef(res);
    a = GdmRes_PopRef(res);
    if (!GDMRES_EMPTY(a) && !GDMRES_EMPTY(b)) {
        s = a->u.str;
        t = b->u.str;
        while (*s != 0 && *t != 0 && *s == *t) {
            s++;
            t++;
        }
        equal = *s == *t;
    } else if (!GDMRES_EMPTY(a) && GDMRES_EMPTY(b))
        equal = *a->u.str == 0;
    else if (GDMRES_EMPTY(a) && !GDMRES_EMPTY(b))
        equal = *b->u.str == 0;
    else
        equal = 1;
    GdmRes_Release(res, &a);
    GdmRes_Release(res, &b);
    if (op == 98)
        equal ^= 1;
    GdmRes_PushInt(res, equal);
}
