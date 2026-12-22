/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpToNumber(struct GdmRes *res)
{
    struct GdmResValue *s;
    const unichar *p;
    int def;
    int value;

    def = GdmRes_PopInt(res);
    s = GdmRes_PopRef(res);
    if (!GDMRES_EMPTY(s)) {
        p = s->u.str;
        value = 0;
        if (*p == '-')
            p++;
        while (*p >= '0' && *p <= '9') {
            value = value * 10 + *p - '0';
            p++;
        }
        if (*s->u.str == '-')
            value = -value;
        if (*p == 0)
            GdmRes_PushInt(res, value);
        else
            GdmRes_PushInt(res, def);
    } else
        GdmRes_PushInt(res, def);
    GdmRes_Release(res, &s);
}
