/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int DsrF_EndTraining(int handle) __asm__("FUN_080b18c4");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_EndTraining(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ecf08");

extern char s_0816bda0[], s_0816bdd0[], s_0816bdfc[], s_0816be24[], s_0816baa8[], s_0816be54[], s_0816be98[];
extern char s_0816bef4[], s_081683fc[], s_0816bf38[], s_0816bf78[], s_081688b8[], s_081688c4[], s_0816bfd4[];
extern char s_0816bfe4[], s_0816c030[];

static inline int SSDsr_EndTraining(struct SSDsr *dsr)
{
    int ret = 0;

    if (dsr->router == 0) {
        ret = 3;
    } else if (dsr->sdtLock == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816baa8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816be54);
        CDispatcher_SendError2Router(dsr->router, s_0816be98);
        ret = 3;
    } else {
        if (StarRec_PAL_MutexWait(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816bef4);
        if (DsrF_EndTraining(dsr->handle) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816be54);
            ret = 3;
            CDispatcher_SendError2Router(dsr->router, s_0816bf38);
        } else {
            dsr->training = 0;
        }
        if (StarRec_PAL_MutexSignal(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816bf78);
    }
    return ret;
}

int DSR_EndTraining(struct SSDsr *handle, struct DsrMessage *msg)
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
            CDispatcher_SendError2Router(dsr->router, s_0816bda0);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816bdd0);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816bdfc);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816be24);
            ret = 1;
        } else {
            if (SSDsr_EndTraining(dsr) != 0)
                err = GCFStruct_AppendIdentFV(response, s_0816bfd4, s_081688b8);
            else
                err = GCFStruct_AppendIdentFV(response, s_0816bfd4, s_081688c4);
            if (err != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816bfe4);
                ret = 1;
            } else if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816c030);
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
