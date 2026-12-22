/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_GetVar(struct GdmRes *res, unsigned int bank, int no, struct GdmResValue **value)
{
    if (res == 0 || res->magic != 0x473a2d29)
        return 3;
    if (bank > 4 || value == 0)
        return 20;
    no += res->banks[bank] - res->stack;
    if (no < 0 || (unsigned int)no >= (unsigned int)res->sp)
        return 21;
    if (GdmResBits_Get(res->refs, no) != 0)
        *value = res->stack[no].ref;
    else {
        res->temp->u.values = (struct GdmResValue **)res->stack[no].ref;
        *value = res->temp;
    }
    return 0;
}
