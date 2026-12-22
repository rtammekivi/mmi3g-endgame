/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpPushIntElement(struct GdmRes *res, unsigned int op)
{
    int bank = op & 7;
    struct GdmResValue *value = GdmRes_GetRef(res, bank, GdmRes_ReadInt(res, (op >> 4) & 3));
    struct GdmResValue *elem;
    int n = GdmRes_ReadUInt8(res);

    GdmRes_MoveStack(res, -n);
    if (res->error == 0) {
        elem = GdmRes_GetElement(res, value, n, &res->stack[res->sp].value, 0);
        if (res->error == 0)
            GdmRes_PushInt(res, (int)elem);
    }
}
