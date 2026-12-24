/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpFieldNumber(struct GdmRes *res)
{
    struct GdmResValue *list;
    struct GdmResValue *path;
    struct GdmResNode *node;
    int no;

    path = GdmRes_PopRef(res);
    no = GdmRes_PopInt(res);
    list = GdmRes_PopRef(res);
    if (res->error == 0) {
        node = GdmRes_FindNode(list, no, path);
        if (node != 0 && node->type <= 1 && node->value != 0 && node->value->len == 1
            && !GDMRES_EMPTY(node->value->u.values[0])) {
            if (node->type == 0)
                GdmRes_PushInt(res, GdmRes_GetNumber(res, node->value->u.values[0]->u.str));
            else
                GdmRes_PushInt(res, GdmRes_StrToInt(node->value->u.values[0]->u.str));
            GdmRes_PushInt(res, node->confidence);
            GdmRes_PushInt(res, 1);
        } else {
            GdmRes_PushInt(res, 0);
            GdmRes_PushInt(res, 0);
            GdmRes_PushInt(res, 0);
        }
        GdmRes_Release(res, &list);
        GdmRes_Release(res, &path);
    }
}
