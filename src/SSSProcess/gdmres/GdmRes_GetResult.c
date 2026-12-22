/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_GetResult(struct GdmRes *res, int id, union GdmResSlot **result)
{
    struct GdmResCall **p;
    struct GdmResCall *call;

    if (res == 0 || res->magic != 0x473a2d29)
        return 3;
    if (result == 0)
        return res->error = 18;
    if (res->call == id)
        GdmRes_FinishCall(res);
    p = &res->calls;
    while (*p != 0) {
        if ((*p)->id == id) {
            call = *p;
            *p = (*p)->next;
            *result = res->stack + call->sp;
            GdmResPool_Put(res->callPool, &call);
            return 0;
        }
        p = &(*p)->next;
    }
    *result = 0;
    return 14;
}
