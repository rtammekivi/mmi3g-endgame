/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpFieldConfidence(struct GdmRes *res)
{
    struct GdmResValue *list;
    struct GdmResValue *path;
    struct GdmResNode *node;
    int no;

    path = GdmRes_PopRef(res);
    no = GdmRes_PopInt(res);
    list = GdmRes_PopRef(res);
    if (res->error == 0) {
        if (GDMRES_EMPTY(path) || path->len == 0) {
            if (GDMRES_EMPTY(list) || no < 0 || no >= list->len) {
                GdmRes_PushInt(res, 0);
                GdmRes_PushInt(res, 0);
                GdmRes_PushInt(res, 0);
            } else {
                GdmRes_PushInt(res, 0);
                GdmRes_PushInt(res, list->u.fields[no].confidence);
                GdmRes_PushInt(res, 1);
            }
        } else {
            node = GdmRes_FindNode(list, no, path);
            GdmRes_PushInt(res, 0);
            GdmRes_PushInt(res, node != 0 ? node->confidence : 0);
            GdmRes_PushInt(res, node != 0);
        }
        GdmRes_Release(res, &list);
        GdmRes_Release(res, &path);
    }
}
