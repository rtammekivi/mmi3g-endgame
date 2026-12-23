/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
unsigned int StarRec_PAL_strlen(const char *s);
int DsrF_SetParams(int handle, const char *params) __asm__("FUN_080a99f8");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int DSR_SetStarRecParams(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080eb27c");

extern char s_0816a1c0[], s_0816a1f4[], s_0816a228[], s_0816a254[], s_0816a288[], s_0816a294[], s_0816a2d0[];
extern char s_0816a2fc[], s_081683fc[], s_081688b8[], s_081688c4[], s_0816a318[], s_0816a328[], s_0816a368[];

static inline int SSDsr_SetStarRecParams(struct SSDsr *dsr, const char *params)
{
    int ret;

    if (params == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816a2d0, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a1f4);
        ret = 3;
    } else if (StarRec_PAL_strlen(params) == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816a2fc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a1f4);
        ret = 3;
    } else if (DsrF_SetParams(dsr->handle, params) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a1f4);
        ret = 3;
    } else {
        ret = 0;
    }
    return ret;
}

int DSR_SetStarRecParams(struct SSDsr *handle, struct DsrMessage *msg)
{
    const char *params = 0;
    void *response = 0;
    struct SSDsr *dsr = handle;
    int ret;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816a1c0);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_0816a1f4);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816a228);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816a254);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0816a288, &params) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a294);
        return 1;
    }
    ret = SSDsr_SetStarRecParams(dsr, params);
    if (ret != 0) {
        if (GCFStruct_AppendIdentFV(response, s_0816a318, s_081688b8) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a328);
            return 1;
        }
    } else {
        if (GCFStruct_AppendIdentFV(response, s_0816a318, s_081688c4) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a328);
            return 1;
        }
    }
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a368);
        return 1;
    }
    return 0;
}
