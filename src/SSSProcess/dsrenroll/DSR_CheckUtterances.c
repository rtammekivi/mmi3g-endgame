/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int DsrF_CheckUtterances(void *handle, const char *rulename, int *patternId, unsigned int *count,
                         int **list) __asm__("FUN_080aee78");
int DSR_CheckUtterances(void *data, struct GCFStruct *msg) __asm__("FUN_08069f58");

extern char s_08136344[], s_0813644c[], s_08136490[], s_081364d4[], s_081364dc[], s_0813a8b4[], s_0813a8e8[],
    s_0813a918[], s_0813a944[], s_0813a978[], s_0813a9b0[], s_0813a9c4[], s_0813a9dc[], s_0813aa00[], s_0813aa10[],
    s_0813aa54[], s_0813aa64[], s_0813aab0[], s_0813aabc[], s_0813ab04[], s_0813ab10[], s_0813ab44[], s_0813ab78[],
    s_0813abac[];

static inline const char *CheckUtterances(struct SSDsrEnroll *enroll, const char *rulename, int *patternId,
                                          unsigned int *count, int **list)
{
    const char *text = s_081364dc;

    if (rulename == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136490, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a8e8);
        return text;
    }
    switch (DsrF_CheckUtterances(SSDsr_GetF12(enroll->dsr), rulename, patternId, count, list)) {
    case 0:
        text = s_081364d4;
        break;
    case 59:
        text = s_0813a9b0;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a8e8);
        break;
    case 55:
        text = s_0813a9c4;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a8e8);
        break;
    default:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a8e8);
        break;
    }
    return text;
}

int DSR_CheckUtterances(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *rulename = 0;
    int patternId = -1;
    unsigned int count = -1;
    int *list = 0;
    void *fv = 0;
    struct GCFStruct *resp = 0;
    unsigned int i;
    const char *text = 0;

    if (data == 0)
        return 1;
    enroll = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a8b4);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a8e8);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a918);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a944);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a978);
        return 1;
    }
    text = CheckUtterances(enroll, rulename, &patternId, &count, &list);
    if (text == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a9dc);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_0813aa00, text) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813aa10);
        return 1;
    }
    if (GCFStruct_AppendIntFV(resp, s_0813aa54, patternId) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813aa64);
        return 1;
    }
    if (GCFStruct_AppendIntFV(resp, s_0813aab0, count) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813aabc);
        return 1;
    }
    if (GCFStruct_InitListFV(&fv, s_0813ab04) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ab10);
        return 1;
    }
    if (StarRec_PAL_strcmp(text, s_081364d4) == 0 && (int)count > 0) {
        for (i = 0; i < count; i++) {
            if (GCFStruct_AppendIntListFV(fv, list[i]) != 0) {
                GCFStruct_FreeFV(fv);
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813abac);
                return 1;
            }
        }
    }
    if (GCFStruct_AppendFV(resp, fv) != 0) {
        GCFStruct_FreeFV(fv);
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ab44);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ab78);
        return 1;
    }
    return 0;
}
