/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResValue *GdmRes_Join(struct GdmRes *res, struct GdmResValue *list, const unichar *sep)
{
    int i;
    const unichar *s;
    unichar *d;
    int len = 0;
    struct GdmResValue *value;

    if (GDMRES_EMPTY(list))
        return res->empty;
    if (sep != 0) {
        s = sep;
        for (; *s++ != 0;)
            len++;
    }
    len *= list->len - 1;
    for (i = 0; i < list->len; i++) {
        if (list->u.values[i] != 0)
            len += list->u.values[i]->len;
    }
    value = GdmRes_NewString(res, len);
    if (res->error != 0)
        return 0;
    d = value->u.str;
    for (i = 0; i < list->len; i++) {
        if (i != 0) {
            if (sep != 0) {
                for (s = sep; *s != 0; s++)
                    *d++ = *s;
            }
        }
        s = list->u.values[i] != 0 ? list->u.values[i]->u.str : 0;
        if (s != 0) {
            for (; *s != 0; s++)
                *d++ = *s;
        }
    }
    *d = 0;
    return value;
}
