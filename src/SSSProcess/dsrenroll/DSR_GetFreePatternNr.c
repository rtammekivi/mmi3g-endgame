/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int playerIsVepFile(const char *name) __asm__("FUN_08065504");

extern char s_08136344[], s_08136384[], s_081363b8[], s_081363ec[], s_08136418[], s_0813644c[], s_08136458[],
    s_08136490[], s_081364b0[], s_081364d4[], s_081364dc[], s_081364e8[], s_0813650c[], s_08136518[], s_08136564[],
    s_08136574[], s_081365b8[];

static inline const char *GetFreePatternNr(struct SSDsrEnroll *enroll, const char *rulename, int *value)
{
    const char *status;
    int rc;

    if (rulename == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136490, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081363b8);
        }
        status = s_081364dc;
    } else if (playerIsVepFile(rulename) != 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_081364b0, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081363b8);
        }
        status = s_081364dc;
    } else {
        *value = -1;
        rc = DSR_GetParam(SSDsr_GetF12(enroll->dsr), 522, rulename, value);
        if (rc == 0) {
            status = s_081364d4;
        } else {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081363b8);
            }
            if (rc == 51)
                status = s_081364d4;
            else
                status = s_081364dc;
        }
    }
    return status;
}

int DSR_GetFreePatternNr(struct SSDsrEnroll *handle, struct GCFStruct *msg) __asm__("FUN_08065be0");

int DSR_GetFreePatternNr(struct SSDsrEnroll *handle, struct GCFStruct *msg)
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
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136384);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081363b8);
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081363ec);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136418);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136458);
        return 1;
    }
    status = GetFreePatternNr(enroll, rulename, &value);
    if (status == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081364e8);
        return 1;
    }
    if (GCFStruct_AppendIntFV(resp, s_0813650c, value) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136518);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_08136564, status) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136574);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081365b8);
        return 1;
    }
    return 0;
}
