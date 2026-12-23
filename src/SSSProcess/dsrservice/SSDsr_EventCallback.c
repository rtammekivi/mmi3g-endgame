/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int SSDSR_SetRecogFinished(struct SSDsr *dsr, int finished) __asm__("FUN_080e6580");
void SSDsr_EventCallback(int handle, int type, struct DsrFrame *frame, struct SSDsr *dsr) __asm__("FUN_080e946c");

extern char s_08168938[], s_0816896c[], s_081689a4[], s_081689e0[], s_08168a2c[], s_08168a78[], s_08168ab4[];
extern char s_08168ad4[], s_08168af0[], s_08168b14[];

void SSDsr_EventCallback(int handle, int type, struct DsrFrame *frame, struct SSDsr *arg)
{
    struct SSDsr *dsr;

    if (arg == 0)
        return;
    dsr = arg;
    if (dsr->router == 0)
        return;
    if (dsr->handle != handle) {
        CDispatcher_SendError2Router(dsr->router, s_08168938);
    } else if (type != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816896c);
    } else if (frame == 0) {
        CDispatcher_SendError2Router(dsr->router, s_081689a4);
    } else {
        switch (frame->type) {
        case 1:
            if (SSDsr_SendDetected(dsr) != 1)
                CDispatcher_SendError2Router(dsr->router, s_081689e0);
            dsr->event = frame->type;
            break;
        case 11:
            if (SSDsr_SendConfirmed(dsr) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08168a2c);
            dsr->event = frame->type;
            break;
        case 2:
            if (SSDSR_SetRecogFinished(dsr, 1) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08168a78);
            dsr->eventValue = frame->f2;
            break;
        case 8:
            if (SSDSR_SetRecogFinished(dsr, 1) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08168a78);
            dsr->eventValue = frame->f2;
            if (SSDsr_SetErrorMsg(dsr, s_08168ab4, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08168b14);
            break;
        case 9:
            if (SSDSR_SetRecogFinished(dsr, 1) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08168a78);
            dsr->eventValue = frame->f2;
            if (SSDsr_SetErrorMsg(dsr, s_08168ad4, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08168b14);
            break;
        default:
            if (SSDsr_SetErrorMsg(dsr, s_08168af0, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08168b14);
            break;
        }
    }
}
