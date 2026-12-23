/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResValue *GdmRes_InsertList(struct GdmRes *res, struct GdmResValue *value, int pos, int count, int refs)
{
    struct GdmResValue *list;
    int len;
    int i;

    if (GDMRES_EMPTY(value)) {
        list = GdmRes_NewList(res, pos + count, refs);
        if (res->error != 0)
            return 0;
        return list;
    }
    len = pos >= value->len ? pos + count : value->len + count;
    list = GdmRes_NewList(res, len, value->type == 4);
    if (res->error != 0)
        return 0;
    if (value->type == 4) {
        struct GdmResValue **src = value->u.values;
        struct GdmResValue **dst = list->u.values;

        for (i = 0; i < value->len && i < pos; i++) {
            *dst = *src++;
            GdmRes_AddRef(*dst++);
        }
        dst += count;
        for (i = pos + count; i < len; i++) {
            *dst = *src++;
            GdmRes_AddRef(*dst++);
        }
    } else {
        int *src = value->u.ints;
        int *dst = list->u.ints;

        for (i = 0; i < value->len && i < pos; i++)
            *dst++ = *src++;
        dst += count;
        for (i = pos + count; i < len; i++)
            *dst++ = *src++;
    }
    GdmRes_Release(res, &value);
    return list;
}
