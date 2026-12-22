/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpFieldNumbers(struct GdmRes *res)
{
    struct GdmResValue *list;
    struct GdmResValue *path;
    struct GdmResValue *value;
    struct GdmResNode *node;
    int no;
    int len;
    int i;

    path = GdmRes_PopRef(res);
    no = GdmRes_PopInt(res);
    list = GdmRes_PopRef(res);
    if (res->error == 0) {
        node = GdmRes_FindNode(list, no, path);
        if (__builtin_expect(node != 0 && node->type <= 1, 1)) {
            len = node->value != 0 ? node->value->len : 0;
            value = GdmRes_NewList(res, len, 0);
            if (res->error != 0)
                return;
            for (i = 0; i < len; i++) {
                if (GDMRES_EMPTY(node->value->u.values[i]))
                    value->u.ints[i] = 0;
                if (node->type == 0)
                    value->u.ints[i] = GdmRes_GetNumber(res, node->value->u.values[i]->u.str);
                else
                    value->u.ints[i] = GdmRes_StrToInt(node->value->u.values[i]->u.str);
            }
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
