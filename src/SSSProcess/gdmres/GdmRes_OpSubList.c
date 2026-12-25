/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpSubList(struct GdmRes *res)
{
    struct GdmResValue *list;
    struct GdmResValue *value;
    void **d;
    int from;
    int to;
    int tmp;

    to = GdmRes_PopInt(res);
    from = GdmRes_PopInt(res);
    list = GdmRes_PopRef(res);
    if (res->error != 0)
        return;
    from = from < 0 ? 0 : from;
    to = to < 0 ? 0 : to;
    if (to < from) {
        tmp = from;
        from = to;
        to = tmp;
    }
    if (!GDMRES_EMPTY(list)) {
        value = GdmRes_NewList(res, to - from + 1, list->type == 4);
        if (res->error != 0)
            return;
        d = value->u.values;
        for (; from <= to && from < list->len; from++) {
            *d++ = list->u.values[from];
            if (list->type == 4)
                GdmRes_AddRef(list->u.values[from]);
        }
        GdmRes_Release(res, &list);
    } else
        value = res->empty;
    GdmRes_PushRef(res, value);
}
