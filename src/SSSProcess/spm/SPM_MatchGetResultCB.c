/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int BuildAndSendGetRecResultResp(void *cdispatcher, int status, struct GCFStruct *msg) __asm__("FUN_08070f58");
int SPMCheckResultList(void *cdispatcher, const char *type, const char *name, char **path) __asm__("FUN_08078d80");
int SPM_MatchGetResultCB(void *data, struct GCFStruct *msg) __asm__("FUN_0807344c");

extern char s_081443b8[], s_08144b5c[], s_08145d78[], s_08145da8[], s_08145dd8[], s_08145e1c[], s_08145e4c[],
    s_08145e58[], s_08145e98[], s_08145ea8[], s_08145eec[], s_08145ef4[], s_08145f30[], s_08145f44[], s_08145f90[],
    s_08145f9c[], s_08145fa8[], s_08145fb4[], s_08145fe8[], s_08146028[], s_08146068[], s_0814607c[], s_081460bc[],
    s_081460f0[];

static inline int CreateGetResultMessage(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out)
{
    int type = 1;
    int ret = 1;
    const char *name = 0;
    char *path = 0;
    const char *column = 0;
    const char *typeName = 0;
    int *nRes = 0;
    struct SPMMsg *msg = 0;
    struct GCFStruct *resp = 0;

    if (GCFStruct_GetString(gcf, s_08145e4c, &name) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145e58);
        ret = 6;
    } else if (GCFStruct_GetString(gcf, s_08145e98, &column) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145ea8);
        ret = 6;
    } else if (GCFStruct_GetInteger(gcf, s_08145eec, &nRes) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145ef4);
        ret = 6;
    } else if (GCFStruct_GetIdentifier(gcf, s_08145f30, &typeName) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145f44);
        ret = 6;
    } else if (StarRec_PAL_strcmp(typeName, s_08145f90) == 0) {
        type = 0;
    } else if (StarRec_PAL_strcmp(typeName, s_08145f9c) == 0) {
        type = 1;
    } else if (StarRec_PAL_strcmp(typeName, s_08145fa8) == 0) {
        type = 2;
    } else {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145fb4);
        ret = 4;
    }
    if (ret == 1) {
        if (StarRec_PAL_strcmp(s_081443b8, name) != 0) {
            if (SPMCheckResultList(spm->cdispatcher, typeName, name, &path) == 0 && path == 0)
                ret = 6;
        }
    }
    if (ret == 1) {
        if (SPMConvert_InitResponse(&resp, gcf) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145fe8);
            ret = 6;
        }
    }
    if (ret == 1) {
        if ((msg = SPMMsg_Create(5)) == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146028);
            ret = 6;
        }
    }
    if (ret == 1 && nRes != 0) {
        if (SPMMsgAddStringParam(msg, s_08146068, name) != 1 || SPMMsgAddStringParam(msg, s_08145e98, column) != 1 ||
            SPMMsgAddIntParam(msg, s_08145eec, *nRes) != 1 || SPMMsgAddIntParam(msg, s_08145f30, type) != 1 ||
            SPMMsgAddGCFParam(msg, s_08144b5c, resp) != 1) {
            ret = 6;
        } else if (path == 0) {
            if (SPMMsgAddStringParam(msg, s_08145e4c, s_081443b8) != 1)
                ret = 6;
        } else {
            if (SPMMsgAddStringParam(msg, s_08145e4c, path) != 1)
                ret = 6;
        }
    }
    if (ret != 1) {
        if (msg != 0)
            SPMMsg_Free(&msg);
        else if (resp != 0)
            SPMConvert_FreeResponse(&resp);
    }
    if (path != 0)
        internStarRec_PAL_free(path);
    *out = msg;
    return ret;
}

int SPM_MatchGetResultCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    struct SPMMsg *threadMsg = 0;
    int status;

    if (spm == 0 || msg == 0)
        return 1;
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145d78);
        return 1;
    }
    if (SPMCheck_GetState(spm->matcher) == 2) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145da8);
        status = 2;
    } else if (SPMCheck_GetState(spm->matcher) == 4) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145dd8);
        status = 6;
    } else if (SPMCheck_GetState(spm->matcher) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145e1c);
        status = 6;
    } else {
        status = CreateGetResultMessage(spm, msg, &threadMsg);
        if (status == 1 && threadMsg == 0)
            status = 6;
    }
    if (status == 1) {
        if (MsgQueue_SendMsg(SPMMatch_GetQueue(spm->matcher), threadMsg, 0) != 0) {
            SPMMsg_Free(&threadMsg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_0814607c);
            status = 6;
        } else if (StarRec_PAL_SemaWait(SPMMatch_GetDoneSema(spm->matcher)) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081460bc);
            status = 6;
        }
    }
    if (status != 1) {
        if (BuildAndSendGetRecResultResp(spm->cdispatcher, status, msg) != 1)
            CDispatcher_SendError2Router(spm->cdispatcher, s_081460f0);
    }
    return 0;
}
