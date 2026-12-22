/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_MoveStack(struct GdmRes *res, int count)
{
    int sp = res->sp + count;

    if (sp > res->stackSize)
        res->error = 12;
    else if (sp < 0)
        res->error = 13;
    else
        res->sp = sp;
}
