/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int GCFStruct_GetInteger(struct DsrMessage *msg, const char *name, int **value);
int DsrF_StartTraining(int handle, int userId) __asm__("FUN_080b1450");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_StartTraining(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080ecce4");

extern char s_0816ba6c[], s_0816ba74[], s_0816bb94[], s_0816bbc0[];
extern char s_0816b9b0[], s_0816b9e0[], s_0816ba10[], s_0816ba38[], s_0816baa8[], s_0816baec[], s_0816bb34[];
extern char s_0816bc04[], s_081683fc[], s_0816bc60[], s_0816bca8[], s_081688b8[], s_081688c4[], s_0816bd08[];
extern char s_0816bd1c[], s_0816bd6c[];

static inline int SSDsr_StartTraining(struct SSDsr *dsr, int userId)
{
    int ret = 0;

    if (dsr->router == 0) {
        ret = 3;
    } else if (dsr->sdtLock == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816baa8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816baec);
        CDispatcher_SendError2Router(dsr->router, s_0816bb34);
        ret = 3;
    } else if (userId < 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816bb94, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816baec);
        CDispatcher_SendError2Router(dsr->router, s_0816bbc0);
        ret = 3;
    } else {
        if (StarRec_PAL_MutexWait(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816bc04);
        if (DsrF_StartTraining(dsr->handle, userId) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816baec);
            ret = 3;
            CDispatcher_SendError2Router(dsr->router, s_0816bc60);
        } else {
            dsr->training = 1;
        }
        if (StarRec_PAL_MutexSignal(dsr->sdtLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_0816bca8);
    }
    return ret;
}

int DSR_StartTraining(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    int *userId = 0;
    int ret = 0;
    int err;

    if (handle == 0) {
        ret = 1;
    } else {
        dsr = handle;
        if (dsr->router == 0) {
            ret = 1;
        } else if (msg == 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816b9b0);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816b9e0);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816ba10);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816ba38);
            ret = 1;
        } else if (GCFStruct_GetInteger(msg, s_0816ba6c, &userId) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816ba74);
            ret = 1;
        } else {
            if (SSDsr_StartTraining(dsr, *userId) != 0)
                err = GCFStruct_AppendIdentFV(response, s_0816bd08, s_081688b8);
            else
                err = GCFStruct_AppendIdentFV(response, s_0816bd08, s_081688c4);
            if (err != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816bd1c);
                ret = 1;
            } else if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816bd6c);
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
