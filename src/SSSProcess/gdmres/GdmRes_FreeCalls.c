/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_FreeCalls(struct GdmRes *res, int sp)
{
    struct GdmResCall **p;
    struct GdmResCall *call;
    int freed = 0;

    p = &res->calls;
    while (*p != 0) {
        if ((*p)->sp >= sp) {
            call = *p;
            *p = (*p)->next;
            GdmResPool_Put(res->callPool, &call);
            freed = 1;
            p = (struct GdmResCall **)*p;
        } else
            p = &(*p)->next;
    }
    return freed;
}
