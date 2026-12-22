/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpLength(struct GdmRes *res)
{
    struct GdmResValue *value;
    const unichar *s;
    int len;

    value = GdmRes_PopRef(res);
    if (res->error == 0) {
        if (!GDMRES_EMPTY(value)) {
            if (value->type == 2) {
                len = 0;
                for (s = value->u.str; *s != 0; s++)
                    len++;
                GdmRes_PushInt(res, len);
            } else
                GdmRes_PushInt(res, value->len);
        } else
            GdmRes_PushInt(res, 0);
        GdmRes_Release(res, &value);
    }
}
