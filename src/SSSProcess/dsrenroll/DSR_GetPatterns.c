/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

const char *GetPatterns(struct SSDsrEnroll *enroll, const char *rulename, const char *pattern) __asm__("FUN_08066228");

int DSR_GetPatterns(struct SSDsrEnroll *handle, struct GCFStruct *msg) __asm__("FUN_080664cc");

extern char s_0813644c[], s_08136c10[], s_08136cc0[], s_08136cf0[], s_08136d18[], s_08136d48[], s_08136d7c[],
    s_08136d84[], s_08136db8[], s_08136dd8[], s_08136de8[], s_08136e28[];

int DSR_GetPatterns(struct SSDsrEnroll *handle, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *rulename = 0;
    const char *pattern = 0;
    struct GCFStruct *resp = 0;
    const char *status;

    if (handle == 0)
        return 1;
    enroll = handle;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136cc0);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136cf0);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136d18);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136d48);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_08136d7c, &pattern) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136d84);
        return 1;
    }
    status = GetPatterns(enroll, rulename, pattern);
    if (status == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136db8);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_08136dd8, status) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136de8);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136e28);
        return 1;
    }
    return 0;
}
