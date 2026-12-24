/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpFieldList(struct GdmRes *res)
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
        if (__builtin_expect(node != 0 && node->type <= 1, 1)) {
            if (node->value != 0) {
                GdmRes_AddRef(node->value);
                GdmRes_PushRef(res, node->value);
            } else {
                GdmRes_PushRef(res, res->empty);
            }
            GdmRes_PushInt(res, node->confidence);
            GdmRes_PushInt(res, 1);
        } else {
            GdmRes_PushRef(res, res->empty);
            GdmRes_PushInt(res, 0);
            GdmRes_PushInt(res, 0);
        }
        GdmRes_Release(res, &list);
        GdmRes_Release(res, &path);
    }
}
