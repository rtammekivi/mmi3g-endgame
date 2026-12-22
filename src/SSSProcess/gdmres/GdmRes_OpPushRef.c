/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpPushRef(struct GdmRes *res, unsigned int op)
{
    int bank = op & 7;
    struct GdmResValue *value = GdmRes_GetRef(res, bank, GdmRes_ReadInt(res, (op >> 4) & 3));

    if (value == 0)
        value = res->empty;
    GdmRes_AddRef(value);
    if (res->error == 0)
        GdmRes_PushRef(res, value);
}
