/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResValue *GdmRes_RemoveList(struct GdmRes *res, struct GdmResValue *value, int pos, int count)
{
    struct GdmResValue *list = res->empty;
    int len;
    int i;

    if (value == 0 || value->type == 0)
        return list;
    if (pos < 0) {
        count += pos;
        pos = 0;
    }
    if (pos >= value->len || count <= 0)
        return value;
    if (pos + count > value->len)
        len = pos;
    else
        len = value->len - count;
    if (len != 0) {
        list = GdmRes_NewList(res, len, value->type == 4);
        if (res->error != 0)
            return 0;
        if (value->type == 4) {
            for (i = 0; i < value->len && i < pos; i++) {
                list->u.values[i] = value->u.values[i];
                GdmRes_AddRef(list->u.values[i]);
            }
            count += i;
            for (i = pos; i < len && count < value->len; i++, count++) {
                list->u.values[i] = value->u.values[count];
                GdmRes_AddRef(list->u.values[i]);
            }
        } else {
            for (i = 0; i < value->len && i < pos; i++)
                list->u.ints[i] = value->u.ints[i];
            for (count += i, i = pos; i < len && count < value->len; count++, i++)
                list->u.ints[i] = value->u.ints[count];
        }
    }
    GdmRes_Release(res, &value);
    return list;
}
