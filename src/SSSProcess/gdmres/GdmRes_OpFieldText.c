/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

extern const unichar d_08179422[];

void GdmRes_OpFieldText(struct GdmRes *res)
{
    struct GdmResValue *list;
    struct GdmResValue *path;
    struct GdmResValue *value;
    struct GdmResNode *node;
    int no;

    path = GdmRes_PopRef(res);
    no = GdmRes_PopInt(res);
    list = GdmRes_PopRef(res);
    if (res->error == 0) {
        node = GdmRes_FindNode(list, no, path);
        if (node != 0 && node->type <= 1) {
            value = GdmRes_Join(res, node->value, d_08179422);
            if (res->error != 0)
                return;
            GdmRes_PushRef(res, value);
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
