/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpSetIntElement(struct GdmRes *res, unsigned int op)
{
    int bank = op & 7;
    int no = GdmRes_ReadInt(res, (op >> 4) & 3);
    int n = GdmRes_ReadUInt8(res);
    const int *index;
    struct GdmResValue *value;
    struct GdmResValue *elem;

    GdmRes_MoveStack(res, -n);
    if (res->error == 0) {
        index = &res->stack[res->sp].value;
        value = GdmRes_GetRef(res, bank, no);
        elem = (struct GdmResValue *)GdmRes_PopInt(res);
        if (res->error == 0) {
            GdmRes_SetElement(res, &value, n, index, elem, 0);
            if (res->error == 0)
                GdmRes_SetRef(res, bank, no, value);
        }
    }
}
