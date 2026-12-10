#include "scp.h"

typedef struct AliveCall {
    int messageType;
    int controlType;
} AliveCall;

typedef struct AliveSvc {
    void *disp;
} AliveSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int sAlive_FreeEventList(AliveSvc *s) __asm__("FUN_0002bd0c");
int sAlive_CBCtrlReset(AliveSvc *s, AliveCall *call) __asm__("FUN_0002bec8");

int sAlive_CBCtrlReset(AliveSvc *s, AliveCall *call)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBCtrlReset(): invalid parameter 'pCallGCFStruct'.");
        ret = 1;
    } else if (call->messageType != 5) {
        CDispatcher_SendError2Router(
            s->disp, "sAlive_CBCtrlReset(): invalid parameter 'pCallGCFStruct->gcfheader.messageType'.");
        ret = 1;
    } else if (call->controlType != 12) {
        CDispatcher_SendError2Router(
            s->disp, "sAlive_CBCtrlReset(): invalid parameter 'pCallGCFStruct->gcfheader.controltype'.");
        ret = 1;
    } else if (sAlive_FreeEventList(s) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBCtrlReset(): sAlive_FreeEventList() failed.");
        ret = 1;
    }
    return ret;
}
