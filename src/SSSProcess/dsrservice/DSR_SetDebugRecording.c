/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetInteger(struct DsrMessage *msg, const char *name, int **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
void SSDSR_SendDebugRecording(int handle, int type, void *result, struct SSDsr *dsr) __asm__("FUN_080eff84");
int DSR_SetDebugRecording(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080efda8");

extern char s_0816fd60[], s_0816fd94[], s_0816fdc8[], s_0816fdf4[], s_0816f72c[], s_0816fe2c[], s_0816fe64[];
extern char s_0816fe70[], s_0816feac[], s_0816fef4[], s_081683fc[], s_0816ff3c[], s_0816ff8c[], s_0816ffe0[];
extern char s_081688b8[], s_081688c4[], s_0816fff8[], s_08170050[];

static inline int SSDSR_SetDebugRecording(struct SSDsr *dsr, int level, int signal)
{
    void *call = 0;
    int ret = 0;

    if (dsr->router == 0) {
        ret = DSR_ERROR;
    } else if (dsr->monitorWrite == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816feac);
        ret = DSR_ERROR;
    } else if (dsr->handle < 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816fef4);
        ret = DSR_ERROR;
    } else {
        if (level >= 0)
            call = SSDSR_SendDebugRecording;
        if (DsrF_RegisterCallbackEx(dsr->handle, signal, call, dsr) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816ff3c);
            CDispatcher_SendError2Router(dsr->router, s_0816ff8c);
            ret = DSR_ERROR;
        }
    }
    return ret;
}

int DSR_SetDebugRecording(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;
    void *response = 0;
    int *level = 0;
    int *signal = 0;
    int ret = 0;
    int err;

    if (handle == 0) {
        ret = 1;
    } else {
        dsr = handle;
        if (dsr->router == 0) {
            ret = 1;
        } else if (msg == 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816fd60);
            ret = 1;
        } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816fd94);
            ret = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(dsr->router, s_0816fdc8);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816fdf4);
            ret = 1;
        } else if (GCFStruct_GetInteger(msg, s_0816f72c, &level) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816fe2c);
            ret = 1;
        } else if (GCFStruct_GetInteger(msg, s_0816fe64, &signal) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_0816fe70);
            ret = 1;
        } else {
            if (SSDSR_SetDebugRecording(dsr, *level, *signal) != 0)
                err = GCFStruct_AppendIdentFV(response, s_0816ffe0, s_081688b8);
            else
                err = GCFStruct_AppendIdentFV(response, s_0816ffe0, s_081688c4);
            if (err != 0) {
                CDispatcher_SendError2Router(dsr->router, s_0816fff8);
                ret = 1;
            }
        }
        if (ret == 0) {
            if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(dsr->router, s_08170050);
            } else {
                response = 0;
            }
        }
        if (response != 0)
            GCFStruct_FreeGCFStruct(response);
    }
    return ret;
}
