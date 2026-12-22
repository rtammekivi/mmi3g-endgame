/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_FinishCall(struct GdmRes *res)
{
    struct GdmResCall *call = res->calls;
    struct GdmResExtern *ext;
    const char *types;
    int n;
    int i;

    if (res->unwindTo != 0)
        GdmRes_Unwind(res, res->unwindTo - res->stack);
    while (call != 0 && call->id != res->call)
        call = call->next;
    if (call != 0 && call->sp == -1) {
        call->sp = res->sp;
        n = res->code->externs[call->func].nparams;
        types = res->code->externs[call->func].types;
        for (i = 0; i < n; i++) {
            if (types[i] >= 1 && types[i] <= 3)
                GdmRes_PushInt(res, 0);
            else
                GdmRes_PushRef(res, res->empty);
        }
        GdmRes_PushInt(res, res->call);
    }
    res->unwindTo = 0;
}
