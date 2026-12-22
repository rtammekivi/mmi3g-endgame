/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpSplit(struct GdmRes *res)
{
    struct GdmResValue *sep = GdmRes_PopRef(res);
    struct GdmResValue *text = GdmRes_PopRef(res);
    struct GdmResValue *list;
    const unichar *p;
    const unichar *begin;
    unichar *out;
    int count;
    int i;

    if (!GDMRES_EMPTY(text)) {
        if (!GDMRES_EMPTY(sep) && sep->u.str != 0 && *sep->u.str != 0) {
            count = 1;
            for (p = text->u.str; *p != 0; p++) {
                if (GdmRes_StrChr(*p, sep->u.str) != 0)
                    count++;
            }
            list = GdmRes_NewList(res, count, 1);
            if (res->error != 0)
                return;
            i = 0;
            begin = text->u.str;
            p = begin;
            while (i < count) {
                if (GdmRes_StrChr(*p, sep->u.str) != 0 || *p == 0) {
                    list->u.values[i] = GdmRes_NewString(res, p - begin);
                    if (res->error != 0)
                        return;
                    out = list->u.values[i]->u.str;
                    while (begin != p)
                        *out++ = *begin++;
                    i++;
                    begin = p + 1;
                }
                p++;
            }
        } else {
            count = 0;
            p = text->u.str;
            while (*p++ != 0)
                count++;
            list = GdmRes_NewList(res, count, 1);
            if (res->error != 0)
                return;
            i = 0;
            for (p = text->u.str; *p != 0; p++) {
                list->u.values[i] = GdmRes_NewString(res, 1);
                if (res->error != 0)
                    return;
                *list->u.values[i++]->u.str = *p;
            }
        }
    } else {
        list = res->empty;
    }
    GdmRes_Release(res, &sep);
    GdmRes_Release(res, &text);
    GdmRes_PushRef(res, list);
}
