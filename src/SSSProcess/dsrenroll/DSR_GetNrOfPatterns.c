/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

extern char s_08136344[], s_0813644c[], s_08136490[], s_081364d4[], s_081364dc[], s_08136564[], s_081365ec[],
    s_08136620[], s_08136650[], s_0813667c[], s_081366b0[], s_081366e8[], s_0813670c[], s_0813671c[], s_08136768[],
    s_081367ac[];

static inline const char *GetNrOfPatterns(struct SSDsrEnroll *enroll, const char *rulename, int *value)
{
    const char *status;
    int rc;

    if (rulename == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136490, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08136620);
        }
        status = s_081364dc;
    } else {
        rc = DSR_GetParam(SSDsr_GetF12(enroll->dsr), 521, rulename, value);
        if (rc == 0) {
            status = s_081364d4;
        } else {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136620);
            }
            status = s_081364dc;
        }
    }
    return status;
}

int DSR_GetNrOfPatterns(struct SSDsrEnroll *handle, struct GCFStruct *msg) __asm__("FUN_08065dd4");

int DSR_GetNrOfPatterns(struct SSDsrEnroll *handle, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *rulename = 0;
    int value = -1;
    struct GCFStruct *resp = 0;
    const char *status = 0;

    if (handle == 0)
        return 1;
    enroll = handle;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081365ec);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136620);
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136650);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813667c);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081366b0);
        return 1;
    }
    status = GetNrOfPatterns(enroll, rulename, &value);
    if (status == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081366e8);
        return 1;
    }
    if (GCFStruct_AppendIntFV(resp, s_0813670c, value) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813671c);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_08136564, status) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136768);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081367ac);
        return 1;
    }
    return 0;
}
