/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpRemove(struct GdmRes *res)
{
    struct GdmResValue *list;
    int from;
    int to;
    int i;

    to = GdmRes_PopInt(res);
    from = GdmRes_PopInt(res);
    list = GdmRes_PopRef(res);
    if (res->error != 0)
        return;
    from = from < 0 ? 0 : from;
    to = to < 0 ? 0 : to;
    if (to < from) {
        i = from;
        from = to;
        to = i;
    }
    GdmRes_PushRef(res, GdmRes_RemoveList(res, list, from, to - from + 1));
}
