/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_PushCopy(struct GdmRes *res, int no)
{
    if ((unsigned int)res->sp >= (unsigned int)res->stackSize) {
        res->error = 12;
        return;
    }
    if (GdmResBits_Get(res->refs, no)) {
        res->stack[res->sp].ref = res->stack[no].ref;
        GdmResBits_Set(res->refs, res->sp);
    } else {
        res->stack[res->sp].ref = res->stack[no].ref;
        GdmResBits_Clear(res->refs, res->sp);
    }
    res->sp++;
}
