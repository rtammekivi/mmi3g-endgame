/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int SPMCheckSCL(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078bb4");
int SCLList_Contains(void *lists, const char *name) __asm__("FUN_08084210");
int SPM_MatchPrepareCB(void *data, struct GCFStruct *msg) __asm__("FUN_08072c70");

extern char s_081443b8[], s_081448a0[], s_08144b5c[], s_08145620[], s_08145650[], s_08145680[], s_081456b0[],
    s_081456f0[], s_08145704[], s_0814573c[], s_08145754[], s_08145794[], s_081457bc[], s_081457f4[], s_08145834[],
    s_08145870[], s_081458ac[], s_081458f0[], s_08145938[], s_0814596c[];

static inline int CreateMatchPrepMsg(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out)
{
    struct SPMMsg *msg = 0;
    const char *temp = 0;
    const char *persistent = 0;
    char *persistentPath = 0;
    int ret = 1;
    char *tempPath = 0;
    struct GCFStruct *resp = 0;

    if (GCFStruct_GetString(gcf, s_081456f0, &temp) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145754);
        ret = 6;
    } else if (StarRec_PAL_strcmp(s_081443b8, temp) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145794);
        ret = 4;
    } else if (SPMCheckSCL(spm->cdispatcher, temp, &tempPath) == 1 || SCLList_Contains(spm->lists, temp) == 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145704);
        ret = 4;
    } else if (GCFStruct_GetString(gcf, s_0814573c, &persistent) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145754);
        ret = 6;
    } else if (StarRec_PAL_strcmp(s_081443b8, persistent) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145794);
        ret = 4;
    } else if (SPMCheckSCL(spm->cdispatcher, persistent, &persistentPath) != 1) {
        if (dynstring_reset(spm->text) != 0)
            CDispatcher_SendError2Router(spm->cdispatcher, s_081457bc);
        else if (dynstring_append(spm->text, s_081457f4, persistentPath) == 0)
            CDispatcher_SendError2Router(spm->cdispatcher, *spm->text);
        ret = 4;
    } else if (SPMConvert_InitResponse(&resp, gcf) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145834);
        ret = 6;
    }
    if (ret == 1 && spm != 0) {
        if ((msg = SPMMsg_Create(10)) == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145870);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringParam(msg, s_081448a0, persistent) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081458ac);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringParam(msg, s_081456f0, temp) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081458ac);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddGCFParam(msg, s_08144b5c, resp) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081458f0);
            ret = 6;
        }
    }
    if (ret != 1 && msg != 0)
        SPMMsg_Free(&msg);
    if (persistentPath != 0) {
        internStarRec_PAL_free(persistentPath);
        persistentPath = 0;
    }
    if (tempPath != 0) {
        internStarRec_PAL_free(tempPath);
        tempPath = 0;
    }
    if (out != 0)
        *out = msg;
    return ret;
}

int SPM_MatchPrepareCB(void *data, struct GCFStruct *msg)
{
    void *matcher = 0;
    struct SPM *spm = data;
    int status;
    struct SPMMsg *threadMsg = 0;
    int res = 0;
    int ret = 0;
    int failed = 0;
    int err = 0;

    if (spm == 0 || msg == 0)
        return 1;
    matcher = spm->matcher;
    if (matcher == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145620);
        if ((err = BuildAndSendSimpleResp(spm->cdispatcher, 6, msg)) != 1)
            ret = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145650);
    } else if (SPMCheck_GetState(matcher) == 2) {
        if (BuildAndSendSimpleResp(spm->cdispatcher, 2, msg) != 1)
            ret = 1;
    } else if (SPMCheck_GetState(matcher) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145680);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if (SPMMatch_SetAbortFlag(spm->matcher, 0) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081456b0);
        res = BuildAndSendSimpleResp(spm->cdispatcher, 6, msg);
        if (res != 1)
            ret = 1;
    } else {
        if ((status = CreateMatchPrepMsg(spm, msg, &threadMsg)) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145938);
            failed = 1;
            if (BuildAndSendSimpleResp(spm->cdispatcher, status, msg) != 1)
                ret = 1;
        } else if ((res = MsgQueue_SendMsg(SPMMatch_GetQueue(matcher), threadMsg, 0)) != 0) {
            failed = 1;
            if ((res = BuildAndSendSimpleResp(spm->cdispatcher, 6, msg)) != 1)
                ret = 1;
        } else if ((res = StarRec_PAL_SemaWait(SPMMatch_GetDoneSema(spm->matcher))) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_0814596c);
            ret = 1;
        }
    }
    if (failed == 1 && threadMsg != 0)
        SPMMsg_Free(&threadMsg);
    return ret;
}
