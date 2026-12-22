/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int SPM_MatchWaitCB(void *data, struct GCFStruct *msg) __asm__("FUN_0807307c");

extern char s_08144b5c[], s_08145a34[], s_08145a64[], s_08145a90[], s_08145ad0[], s_08145b04[], s_08145b38[];

int SPM_MatchWaitCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    void *matcher = 0;
    struct SPMMsg *threadMsg = 0;
    struct GCFStruct *resp = 0;

    if (spm == 0 || msg == 0)
        return 1;
    matcher = spm->matcher;
    if (matcher == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145a34);
        return 1;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145a64);
        return 0;
    }
    switch (SPMCheck_GetState(matcher)) {
    case 0:
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            return 1;
        break;
    case 1:
        if (BuildAndSendSimpleResp(spm->cdispatcher, 1, msg) != 1)
            return 1;
        break;
    case 4:
        if (BuildAndSendSimpleResp(spm->cdispatcher, SPMCheck_GetError(matcher), msg) != 1)
            return 1;
        break;
    case 2:
        threadMsg = SPMMsg_Create(4);
        if (threadMsg == 0) {
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
                return 1;
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145a90);
            return 1;
        }
        if (SPMInitResponse(&resp, msg) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145ad0);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
                return 0;
            return 1;
        }
        if (SPMMsgAddGCFParam(threadMsg, s_08144b5c, resp) != 1) {
            SPMMsg_Free(&threadMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145b04);
            SPMFreeResponse(&resp);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
                return 0;
            return 1;
        }
        if (MsgQueue_SendMsg(SPMMatch_GetQueue(matcher), threadMsg, 0) != 0) {
            SPMMsg_Free(&threadMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145b38);
            BuildAndSendSimpleResp(spm->cdispatcher, 6, msg);
            return 1;
        }
        break;
    case 3:
        if (BuildAndSendSimpleResp(spm->cdispatcher, 3, msg) != 1)
            return 1;
        break;
    }
    return 0;
}
