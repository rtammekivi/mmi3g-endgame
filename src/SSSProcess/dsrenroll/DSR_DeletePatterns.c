/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *name, int **value);
const char *DeletePatterns(struct SSDsrEnroll *enroll, const char *rulename, int number) __asm__("FUN_08066e38");

int DSR_DeletePatterns(struct SSDsrEnroll *handle, struct GCFStruct *msg) __asm__("FUN_08066fd8");

extern char s_0813644c[], s_0813650c[], s_081375f0[], s_08137620[], s_08137654[], s_08137680[], s_081376b4[],
    s_081376ec[], s_08137724[], s_08137744[], s_08137754[], s_08137798[];

int DSR_DeletePatterns(struct SSDsrEnroll *handle, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *rulename = 0;
    int *number = 0;
    struct GCFStruct *resp = 0;
    const char *status;

    if (handle == 0)
        return 1;
    enroll = handle;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137620);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081375f0);
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137654);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137680);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081376b4);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_0813650c, &number) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081376ec);
        return 1;
    }
    status = DeletePatterns(enroll, rulename, *number);
    if (status == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137724);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_08137744, status) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137754);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137798);
        return 1;
    }
    return 0;
}
