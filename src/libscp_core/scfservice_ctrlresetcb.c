#include "scp.h"

typedef struct ResetCall {
    int messageType;
    int controlType;
} ResetCall;

typedef struct ResetSvc {
    void *disp;
} ResetSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int sSCFService_UnloadFiles(ResetSvc *s) __asm__("FUN_0002b120");
int sSCFService_CtrlResetCallback(ResetSvc *s, ResetCall *call) __asm__("FUN_0002b204");

int sSCFService_CtrlResetCallback(ResetSvc *s, ResetCall *call)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_CtrlResetCallback(): invalid parameter 'pCallGCFStruct'.");
        ret = 1;
    } else if (call->messageType != 5) {
        CDispatcher_SendError2Router(
            s->disp, "sSCFService_CtrlResetCallback(): invalid parameter 'pCallGCFStruct->gcfheader.messageType'.");
        ret = 1;
    } else if (call->controlType != 12) {
        CDispatcher_SendError2Router(
            s->disp, "sSCFService_CtrlResetCallback(): invalid parameter 'pCallGCFStruct->gcfheader.controltype'.");
        ret = 1;
    } else if (sSCFService_UnloadFiles(s) != 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_CtrlResetCallback(): sSCFService_UnloadFiles() failed.");
        ret = 1;
    }
    return ret;
}
