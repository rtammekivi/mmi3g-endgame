/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int DSR_AbortRecog(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ec7b8");

extern char s_0816b290[], s_0816b2c0[], s_08168db4[], s_0816b30c[], s_0816b334[], s_0816b364[], s_0816b3a0[];
extern char s_0816b3dc[], s_081688b8[], s_081688c4[], s_0816b3e8[], s_0816b428[];

int DSR_AbortRecog(struct SSDsr *handle, struct DsrMessage *msg)
{
    void *response = 0;
    struct SSDsr *dsr = handle;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816b290);
        return 1;
    }
    if (dsr->audioLock == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816b2c0);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_08168db4);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816b30c);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816b334);
        return 1;
    }
    if (StarRec_PAL_MutexWait(dsr->audioLock) != 0)
        CDispatcher_SendError2Router(dsr->router, s_0816b364);
    if (SSDsr_HandleTimeout(dsr) != 0) {
        if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816b3a0);
        if (GCFStruct_AppendIdentFV(response, s_0816b3dc, s_081688b8) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816b3e8);
            return 1;
        }
    } else {
        if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816b3a0);
        if (GCFStruct_AppendIdentFV(response, s_0816b3dc, s_081688c4) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816b3e8);
            return 1;
        }
    }
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816b428);
        return 1;
    }
    return 0;
}
