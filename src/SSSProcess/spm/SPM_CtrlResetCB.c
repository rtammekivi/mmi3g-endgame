/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int SPM_CtrlResetCB(void *data) __asm__("FUN_0807180c");

extern char s_08143fc4[], s_08144000[], s_08144040[], s_0814407c[], s_081440c4[], s_08144104[], s_08144140[],
    s_08144178[], s_081441b0[], s_081441e4[], s_081441f0[], s_0814423c[], s_08144278[], s_081442b0[];

int SPM_CtrlResetCB(void *data)
{
    struct SPMMsg *convertMsg = 0;
    struct SPMMsg *matchMsg = 0;
    int ret = 1;
    struct SPM *spm = data;

    if (spm == 0)
        return 1;
    if ((convertMsg = SPMMsg_Create(6)) == 0 || (matchMsg = SPMMsg_Create(6)) == 0) {
        ret = 0;
        CDispatcher_SendError2Router(spm->cdispatcher, s_08143fc4);
    }
    if (ret == 1) {
        if (SPMConvert_SetAbortFlag(spm->converter, 1) != 1) {
            SPMMsg_Free(&convertMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144000);
            ret = 0;
        } else if (SPMConvert_SetAbort(spm->converter) != 1) {
            SPMMsg_Free(&convertMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144040);
            ret = 0;
        } else if (MsgQueue_SendMsg(SPMConvert_GetQueue(spm->converter), convertMsg, 0) != 0) {
            SPMMsg_Free(&convertMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_0814407c);
            ret = 0;
        }
        if (SPMMatch_SetAbortFlag(spm->matcher, 1) != 1) {
            SPMMsg_Free(&matchMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_081440c4);
            ret = 0;
        } else if (SPMMatch_SetAbort(spm->matcher) != 1) {
            SPMMsg_Free(&convertMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144104);
            ret = 0;
        } else if (MsgQueue_SendMsg(SPMMatch_GetQueue(spm->matcher), matchMsg, 0) != 0) {
            SPMMsg_Free(&matchMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_0814407c);
            ret = 0;
        }
        if (ret == 1) {
            if (StarRec_PAL_SemaWait(SPMMatch_GetAbortSema(spm->matcher)) != 0) {
                ret = 0;
                CDispatcher_SendError2Router(spm->cdispatcher, s_08144140);
            }
            if (StarRec_PAL_SemaWait(SPMConvert_GetAbortSema(spm->converter)) != 0) {
                ret = 0;
                CDispatcher_SendError2Router(spm->cdispatcher, s_08144178);
            }
            if (ret == 1 && SCLList_Clear(spm->lists) != 1)
                CDispatcher_SendError2Router(spm->cdispatcher, s_081441b0);
        }
    }
    if (spm->tracing == 1 && Tracer_DeleteElemsOfTraceObject(spm->tracer, s_081441e4) != 0)
        CDispatcher_SendError2Router(spm->cdispatcher, s_081441f0);
    if (SPMConvert_SetAbortFlag(spm->converter, 0) != 1)
        CDispatcher_SendError2Router(spm->cdispatcher, s_081442b0);
    else if (SPMConvert_ResetAbort(spm->converter) != 1)
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814423c);
    else if (SPMMatch_ResetAbort(spm->matcher) != 1)
        CDispatcher_SendError2Router(spm->cdispatcher, s_08144278);
    else if (SPMMatch_SetAbortFlag(spm->matcher, 0) != 1)
        CDispatcher_SendError2Router(spm->cdispatcher, s_081442b0);
    return 0;
}
