/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_StartEvent(struct GdmRes *res)
{
    GdmRes_SaveFrame(res);
    res->frame = res->stack + res->sp;
    res->pc = res->entry = res->code->events[res->event];
    res->state = 7;
}
