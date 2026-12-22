/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int playerIsTep(const char *name) __asm__("FUN_080654d0");
int DSR_GetState(void *handle, unsigned short *state) __asm__("FUN_080aee18");
int DsrF_AbortEnroll(void *handle) __asm__("FUN_080af980");
int SSDsr_HandleTimeout(void *dsr) __asm__("FUN_080e963c");
int DSR_AbortEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_0806aa50");

extern char s_08136344[], s_081364d4[], s_081364dc[], s_0813b5ec[], s_0813b61c[], s_0813b648[], s_0813b670[],
    s_0813b6a0[], s_0813b6c0[], s_0813b6cc[], s_0813b70c[];

static inline const char *AbortEnroll(struct SSDsrEnroll *enroll)
{
    struct { unsigned short state; } s;

    if (DSR_GetState(SSDsr_GetF12(enroll->dsr), &s.state) != 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b61c);
        return s_081364dc;
    }
    if (s.state == 12 || s.state == 10) {
        if (SSDsr_HandleTimeout(enroll->dsr) != 0)
            return s_081364dc;
    }
    if (DSR_GetState(SSDsr_GetF12(enroll->dsr), &s.state) != 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b61c);
        return s_081364dc;
    }
    if (s.state == 14 || s.state == 11 || s.state == 13 || s.state == 15) {
        if (DsrF_AbortEnroll(SSDsr_GetF12(enroll->dsr)) != 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b61c);
            return s_081364dc;
        }
    }
    if (playerIsTep(enroll->enrollRule) != 0)
        SSDsrEnroll_StorePattern(enroll, enroll->f40, enroll->enrollRule);
    enroll->f40 = -1;
    if (enroll->enrollRule != 0) {
        internStarRec_PAL_free(enroll->enrollRule);
        enroll->enrollRule = 0;
    }
    if (enroll->patternname != 0) {
        internStarRec_PAL_free(enroll->patternname);
        enroll->patternname = 0;
    }
    return s_081364d4;
}

int DSR_AbortEnroll(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    struct GCFStruct *resp = 0;
    const char *text = 0;

    if (data == 0)
        return 1;
    enroll = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b5ec);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b61c);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b648);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b670);
        return 1;
    }
    text = AbortEnroll(enroll);
    if (text == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b6a0);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_0813b6c0, text) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b6cc);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b70c);
        return 1;
    }
    return 0;
}
