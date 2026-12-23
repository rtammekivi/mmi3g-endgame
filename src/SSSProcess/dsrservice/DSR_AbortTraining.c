/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int DsrF_AbortTraining(int handle) __asm__("FUN_080b1554");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_AbortTraining(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ed0d0");

extern char s_0816c060[], s_0816c090[], s_0816c0c0[], s_0816c0e8[], s_0816baa8[], s_0816c11c[], s_0816c164[];
extern char s_0816c1c4[], s_081683fc[], s_0816c208[], s_0816bf78[], s_081688b8[], s_081688c4[], s_0816c250[];
extern char s_0816c264[], s_0816c2b4[];

static inline int SSDsr_AbortTraining(struct SSDsr *dsr)
{
    int ret = 0;

    if (dsr->router == 0) {
        ret = 3;
    } else if (dsr->sdtLock == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816baa8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816c11c);
        CDispatcher_SendError2Router(dsr->router, s_0816c164);
        ret = 3;
    } else {
        if (StarRec_PAL_MutexWait(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816c1c4);
        if (DsrF_AbortTraining(dsr->handle) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816c11c);
            ret = 3;
            CDispatcher_SendError2Router(dsr->router, s_0816c208);
        } else {
            dsr->training = 0;
        }
        if (StarRec_PAL_MutexSignal(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816bf78);
    }
    return ret;
}

int DSR_AbortTraining(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    int ret = 0;
    int err;

    if (handle == 0) {
        ret = 1;
    } else {
        dsr = handle;
        if (dsr->router == 0) {
            ret = 1;
        } else if (msg == 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816c060);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816c090);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816c0c0);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816c0e8);
            ret = 1;
        } else {
            if (SSDsr_AbortTraining(dsr) != 0)
                err = GCFStruct_AppendIdentFV(response, s_0816c250, s_081688b8);
            else
                err = GCFStruct_AppendIdentFV(response, s_0816c250, s_081688c4);
            if (err != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816c264);
                ret = 1;
            } else if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816c2b4);
                ret = 1;
            } else {
                response = 0;
            }
        }
        if (response != 0)
            GCFStruct_FreeGCFStruct(response);
    }
    return ret;
}
