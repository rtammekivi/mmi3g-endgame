/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int DSR_GetPatternNrList(struct SSDsrEnroll *handle, struct GCFStruct *msg) __asm__("FUN_0806604c");

extern char s_0813644c[], s_081364d4[], s_08136564[], s_08136840[], s_08136874[], s_081368a8[], s_081368d4[],
    s_08136908[], s_08136940[], s_08136964[], s_08136978[], s_081369ac[], s_081369e0[], s_08136a24[], s_08136a58[];

int DSR_GetPatternNrList(struct SSDsrEnroll *handle, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *rulename = 0;
    int count = -1;
    int *list = 0;
    void *fv = 0;
    struct GCFStruct *resp = 0;
    unsigned int i = 0;
    const char *status;

    if (handle == 0)
        return 1;
    enroll = handle;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136840);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136874);
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081368a8);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081368d4);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136908);
        return 1;
    }
    status = GetPatternNrList(enroll, rulename, &count, &list);
    if (status == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136940);
        return 1;
    }
    if (GCFStruct_InitListFV(&fv, s_08136964) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136978);
        return 1;
    }
    if (StarRec_PAL_strcmp(status, s_081364d4) == 0 && count > 0) {
        for (i = 0; i < count; i++) {
            if (GCFStruct_AppendIntListFV(fv, list[i]) != 0) {
                GCFStruct_FreeFV(fv);
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136a58);
                return 1;
            }
        }
    }
    if (GCFStruct_AppendFV(resp, fv) != 0) {
        GCFStruct_FreeFV(fv);
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081369ac);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_08136564, status) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081369e0);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136a24);
        return 1;
    }
    return 0;
}
