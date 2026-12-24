/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpSubString(struct GdmRes *res)
{
    struct GdmResValue *str;
    struct GdmResValue *value;
    unichar *d;
    int from;
    int to;
    int i;
    int tmp;

    to = GdmRes_PopInt(res);
    from = GdmRes_PopInt(res);
    str = GdmRes_PopRef(res);
    if (from < 0)
        from = 0;
    if (to < 0)
        to = 0;
    if (to < from) {
        tmp = from;
        from = to;
        to = tmp;
    }
    if (!GDMRES_EMPTY(str)) {
        value = GdmRes_NewString(res, to - from + 1);
        if (res->error != 0)
            return;
        d = value->u.str;
        for (i = from; i <= to && i < str->len; i++)
            *d++ = str->u.str[i];
        GdmRes_Release(res, &str);
    } else {
        value = res->empty;
    }
    GdmRes_PushRef(res, value);
}
