/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline struct GdmResValue *GdmRes_InsertString(struct GdmRes *res, struct GdmResValue *value, int pos, int count)
{
    struct GdmResValue *result;
    const unichar *s;
    unichar *d;
    int old;
    int i;

    if (GDMRES_EMPTY(value)) {
        result = GdmRes_NewString(res, pos + count);
        if (res->error != 0)
            return 0;
        return result;
    }
    old = GdmRes_StrLen(value);
    result = GdmRes_NewString(res, (pos >= old ? pos + count : old + count));
    if (result == 0)
        return 0;
    d = result->u.str;
    s = value->u.str;
    for (i = 0; i < old && i < pos; i++)
        *d++ = *s++;
    for (i = old; i < pos; i++)
        *d++ = ' ';
    d += count;
    while (*s != 0)
        *d++ = *s++;
    *d = 0;
    GdmRes_Release(res, &value);
    return result;
}

struct GdmResValue *GdmRes_ResizeString(struct GdmRes *res, struct GdmResValue *value, int len)
{
    int pos = GdmRes_StrLen(value);

    return GdmRes_InsertString(res, value, pos, len - pos);
}
