/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SSDsr_SetTimer(void *dsr, void *call, void *arg) __asm__("FUN_080e6698");
int SSDsr_Finish(void *dsr) __asm__("FUN_080e9970");
int SSDsrEnroll_HandleTimeout(void *data) __asm__("FUN_08069598");
int DSR_Finish(void *data, struct GCFStruct *msg) __asm__("FUN_08069868");

extern char s_081364d4[], s_081364dc[], s_08139cb4[], s_0813a188[], s_0813a1c8[], s_0813a1f4[], s_0813a21c[],
    s_0813a240[], s_0813a26c[], s_0813a28c[], s_0813a2b0[], s_0813a2c0[], s_0813a2fc[];

int DSR_Finish(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    struct GCFStruct *resp = 0;
    int ret;

    if (data == 0)
        return 1;
    enroll = data;
    if (enroll->f72 == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a188);
        return 1;
    }
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a1c8);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a1f4);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a21c);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a240);
        return 1;
    }
    if (StarRec_PAL_MutexWait(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a26c);
    if (enroll->f120 == 1) {
        if (SSDsr_SetTimer(enroll->dsr, 0, 0) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139cb4);
    }
    if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a28c);
    if (SSDsrEnroll_HandleTimeout(enroll) != 1 || SSDsr_Finish(enroll->dsr) != 0)
        ret = GCFStruct_AppendIdentFV(resp, s_0813a2b0, s_081364dc);
    else
        ret = GCFStruct_AppendIdentFV(resp, s_0813a2b0, s_081364d4);
    if (ret != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a2c0);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a2fc);
        return 1;
    }
    return 0;
}
