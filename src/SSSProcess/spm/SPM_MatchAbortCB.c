/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int SPM_MatchAbortCB(void *data, struct GCFStruct *msg) __asm__("FUN_08073260");

extern char s_08144b5c[], s_08145ad0[], s_08145b04[], s_08145bc4[], s_08145bf4[], s_08145c20[], s_08145c60[],
    s_08145c8c[], s_08145ccc[], s_08145d18[], s_08145d48[];

int SPM_MatchAbortCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    void *matcher = 0;
    struct SPMMsg *threadMsg = 0;
    struct GCFStruct *resp = 0;

    if (spm == 0 || msg == 0)
        return 1;
    matcher = spm->matcher;
    if (matcher == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145bc4);
        return 1;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145bf4);
        return 0;
    }
    switch (SPMCheck_GetState(matcher)) {
    case 1:
    case 3:
        if (BuildAndSendSimpleResp(spm->cdispatcher, 1, msg) != 1)
            return 1;
        break;
    case 2:
        if (SPMMatch_SetAbortFlag(spm->matcher, 1) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145c20);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
                return 0;
            return 1;
        }
        if (SPMMatch_SetAbort(spm->matcher) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145c60);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
                return 1;
        }
        threadMsg = SPMMsg_Create(7);
        if (threadMsg == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145c8c);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
                return 0;
            return 1;
        }
        if (SPMInitResponse(&resp, msg) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145ad0);
            SPMMsg_Free(&threadMsg);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
                return 0;
            return 1;
        }
        if (SPMMsgAddGCFParam(threadMsg, s_08144b5c, resp) != 1) {
            SPMMsg_Free(&threadMsg);
            SPMFreeResponse(&resp);
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145b04);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
                return 0;
            return 1;
        }
        if (MsgQueue_SendMsg(SPMMatch_GetQueue(matcher), threadMsg, 0) != 0) {
            SPMMsg_Free(&threadMsg);
            SPMFreeResponse(&resp);
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145ccc);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
                return 0;
            return 1;
        }
        if (StarRec_PAL_SemaWait(SPMMatch_GetDoneSema(spm->matcher)) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145d18);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
                return 0;
            return 1;
        }
        break;
    case 0:
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145d48);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            return 1;
        break;
    case 4:
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            return 1;
        break;
    }
    return 0;
}
