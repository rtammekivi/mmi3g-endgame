/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpFieldRange(struct GdmRes *res)
{
    struct GdmResValue *list;
    int no;

    no = GdmRes_PopInt(res);
    list = GdmRes_PopRef(res);
    if (res->error == 0) {
        if (GDMRES_EMPTY(list) || no < 0 || no >= list->len) {
            GdmRes_PushInt(res, 0);
            GdmRes_PushInt(res, 0);
        } else {
            GdmRes_PushInt(res, list->u.fields[no].begin);
            GdmRes_PushInt(res, list->u.fields[no].end);
        }
        GdmRes_Release(res, &list);
    }
}
