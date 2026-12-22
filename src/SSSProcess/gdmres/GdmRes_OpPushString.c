/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpPushString(struct GdmRes *res, int no)
{
    int len;
    const unichar *s = GdmRes_GetString(res, no, &len);
    struct GdmResValue *value = GdmRes_NewString(res, len);
    int i;

    if (res->error == 0) {
        for (i = 0; i < len; i++)
            value->u.str[i] = s[i];
        GdmRes_PushRef(res, value);
    }
}
