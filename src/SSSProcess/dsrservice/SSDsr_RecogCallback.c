/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08168938[], s_0816896c[], s_081689a4[], s_08168b4c[], s_08168b80[];

void SSDsr_RecogCallback(int handle, int type, struct DsrFrame *frame, struct SSDsr *dsr)
{
    if (dsr == 0 || dsr->router == 0)
        return;
    if (dsr->handle != handle) {
        CDispatcher_SendError2Router(dsr->router, s_08168938);
    } else if (type != 7) {
        CDispatcher_SendError2Router(dsr->router, s_0816896c);
    } else if (frame == 0) {
        CDispatcher_SendError2Router(dsr->router, s_081689a4);
    } else if (dsr->vqv == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08168b4c);
    } else {
        if (SSDsr_WriteFrame(dsr->vqv, frame->type, frame->data) == 1)
            return;
        CDispatcher_SendError2Router(dsr->router, s_08168b80);
    }
}

