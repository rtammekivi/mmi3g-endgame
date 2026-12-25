/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline struct GdmResValue *GdmRes_Unshare(struct GdmRes *res, struct GdmResValue *value)
{
    if (value->refs == 1)
        return value;
    switch (value->type) {
    case 3:
    case 4:
        return GdmRes_ResizeList(res, value, value->len);
    case 2:
        return GdmRes_ResizeString(res, value, value->len);
    case 5:
        return 0;
    default:
        return 0;
    }
}

static inline void GdmRes_DefaultElement(struct GdmRes *res, struct GdmResValue **elem)
{
    if (*elem == 0)
        *elem = res->empty;
}

void GdmRes_SetElement(struct GdmRes *res, struct GdmResValue **value, int n, const int *index, struct GdmResValue *elem,
                       int refs)
{
    struct GdmResValue *copy;

    if (*index + 1 < 0) {
        res->error = 10;
        return;
    }
    if (GDMRES_EMPTY(*value)) {
        *value = GdmRes_NewList(res, *index + 1, n > 1 ? 1 : refs);
        if (res->error != 0)
            return;
    }
    if (*index < 0) {
        res->error = 10;
        return;
    }
    if (*index >= (*value)->len) {
        *value = GdmRes_ResizeList(res, *value, *index + 1);
        if (res->error != 0)
            return;
    }
    copy = GdmRes_Unshare(res, *value);
    *value = copy;
    if (res->error != 0)
        return;
    if (n > 1)
        GdmRes_SetElement(res, &copy->u.values[*index], n - 1, index + 1, elem, refs);
    else if (refs) {
        GdmRes_DefaultElement(res, &elem);
        GdmRes_Release(res, &copy->u.values[*index]);
        (*value)->u.values[*index] = elem;
    } else
        copy->u.values[*index] = elem;
}
