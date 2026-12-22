/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpPopRef(struct GdmRes *res, unsigned int op)
{
    struct GdmResValue *value = GdmRes_PopRef(res);
    int bank = op & 7;
    int no = GdmRes_ReadInt(res, (op >> 4) & 3);
    struct GdmResValue *old = GdmRes_GetRef(res, bank, no);

    GdmRes_Release(res, &old);
    if (value == 0)
        value = res->empty;
    GdmRes_SetRef(res, bank, no, value);
}
