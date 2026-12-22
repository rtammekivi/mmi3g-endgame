/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_AbortCalls(struct GdmRes *res, int func)
{
    struct GdmResCall *call;

    for (call = res->calls; call != 0; call = call->next)
        if (func == -1 || call->func == func)
        call->f12 = 1;
}
