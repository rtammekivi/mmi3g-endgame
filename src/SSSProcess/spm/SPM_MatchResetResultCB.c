/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int BuildAndSendGetRecResultResp(void *cdispatcher, int status, struct GCFStruct *msg) __asm__("FUN_08070f58");
int SPM_MatchResetResultCB(void *data, struct GCFStruct *msg) __asm__("FUN_080737cc");

extern char s_08144b5c[], s_0814612c[], s_08146160[], s_08146194[], s_081461c8[], s_081461fc[], s_08146240[],
    s_0814627c[], s_081462b4[], s_08146304[];

int SPM_MatchResetResultCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    void *matcher = 0;
    struct SPMMsg *threadMsg = 0;
    struct GCFStruct *resp = 0;

    if (spm == 0 || msg == 0)
        return 1;
    matcher = spm->matcher;
    if (matcher == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814612c);
        return 1;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146160);
        return 0;
    }
    if (SPMCheck_GetState(matcher) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146194);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
            return 0;
        return 1;
    }
    if (SPMCheck_GetState(matcher) == 2) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081461c8);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
            return 0;
        return 1;
    }
    threadMsg = SPMMsg_Create(3);
    if (threadMsg == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081461fc);
        BuildAndSendSimpleResp(spm->cdispatcher, 6, msg);
        return 1;
    }
    if (SPMInitResponse(&resp, msg) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146240);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
            return 0;
        return 1;
    }
    if (SPMMsgAddGCFParam(threadMsg, s_08144b5c, resp) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814627c);
        SPMFreeResponse(&resp);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) == 1)
            return 0;
        return 1;
    }
    if (MsgQueue_SendMsg(SPMMatch_GetQueue(matcher), threadMsg, 0) != 0) {
        SPMMsg_Free(&threadMsg);
        CDispatcher_SendError2Router(spm->cdispatcher, s_081462b4);
        BuildAndSendGetRecResultResp(spm->cdispatcher, 6, msg);
        return 1;
    }
    if (StarRec_PAL_SemaWait(SPMMatch_GetDoneSema(spm->matcher)) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146304);
        BuildAndSendGetRecResultResp(spm->cdispatcher, 6, msg);
        return 1;
    }
    return 0;
}
