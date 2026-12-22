/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int playerIsTep(const char *name) __asm__("FUN_080654d0");
int DsrF_EndEnroll(void *handle, int *patternId) __asm__("FUN_080af710");
int DSR_EndEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_0806a83c");

extern char s_08136344[], s_081364d4[], s_081364dc[], s_0813aa54[], s_0813b464[], s_0813b490[], s_0813b4bc[],
    s_0813b4e0[], s_0813b50c[], s_0813b528[], s_0813b538[], s_0813b578[], s_0813b5c0[];

static inline const char *EndEnroll(struct SSDsrEnroll *enroll, int *patternId)
{
    const char *text = s_081364d4;

    switch (DsrF_EndEnroll(SSDsr_GetF12(enroll->dsr), patternId)) {
    case 0:
        break;
    case 50:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b490);
        break;
    case 51:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b490);
        break;
    case 54:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b490);
        break;
    case 55:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b490);
        break;
    case 56:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b490);
        break;
    case 57:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b490);
        break;
    default:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b490);
        break;
    }
    if (StarRec_PAL_strcmp(text, s_081364dc) == 0 && playerIsTep(enroll->enrollRule) != 0)
        SSDsrEnroll_StorePattern(enroll, enroll->f40, enroll->enrollRule);
    if (enroll->enrollRule != 0) {
        internStarRec_PAL_free(enroll->enrollRule);
        enroll->enrollRule = 0;
    }
    enroll->f40 = -1;
    return text;
}

int DSR_EndEnroll(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    int patternId = -1;
    struct GCFStruct *resp = 0;
    const char *text = 0;

    if (data == 0)
        return 1;
    enroll = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b464);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b490);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b4bc);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b4e0);
        return 1;
    }
    text = EndEnroll(enroll, &patternId);
    if (text == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b50c);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_0813b528, text) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b538);
        return 1;
    }
    if (GCFStruct_AppendIntFV(resp, s_0813aa54, patternId) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b578);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b5c0);
        return 1;
    }
    return 0;
}
