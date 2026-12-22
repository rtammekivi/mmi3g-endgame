/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpInsert(struct GdmRes *res, int op)
{
    int value = 0;
    int pos;
    struct GdmResValue *ref = 0;
    struct GdmResValue *list;
    int refs = op == 192;

    if (refs)
        ref = GdmRes_PopRef(res);
    else
        value = GdmRes_PopInt(res);
    pos = GdmRes_PopInt(res);
    list = GdmRes_PopRef(res);
    if (res->error != 0)
        return;
    if (pos >= 0) {
        list = GdmRes_InsertList(res, list, pos, 1, refs);
        if (res->error != 0)
            return;
        if (refs)
            list->u.values[pos] = ref;
        else
            list->u.ints[pos] = value;
    } else {
        res->error = 10;
    }
    GdmRes_PushRef(res, list);
}
