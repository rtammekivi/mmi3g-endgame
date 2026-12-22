/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_Continue(struct GdmRes *res) __asm__("FUN_080a5aa0");

int GdmRes_StartDebug(struct GdmRes *res)
{
    if (res->startEvent == -1)
        return 0;
    GdmRes_FillArgs(res);
    res->args->u.ints[0]--;
    res->event = res->startEvent;
    GdmRes_AddRef(res->args);
    GdmRes_PushRef(res, res->args);
    GdmRes_Continue(res);
    if (res->error == 0) {
        res->unwindTo = &res->stack[res->sp] - 1;
        res->runState = 2;
        return 3;
    }
    return 0;
}
