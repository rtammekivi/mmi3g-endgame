/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int SSDsr_GetStarRecParam(struct SSDsr *dsr, const char *name, char **value) __asm__("FUN_080eb3fc");
int DSR_GetStarRecParam(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080eb60c");

extern char s_0816a534[], s_0816a4d8[], s_0816a568[], s_0816a594[], s_0816a5c8[], s_0816a5d0[], s_0816a604[];
extern char s_08166660[], s_081688b8[], s_081688c4[], s_0816a610[], s_0816a620[], s_0816a668[], s_0816a6ac[];

int DSR_GetStarRecParam(struct SSDsr *handle, struct DsrMessage *msg)
{
    const char *param = 0;
    char *value = 0;
    void *response = 0;
    struct SSDsr *dsr = handle;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816a534);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_0816a4d8);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_0816a568);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816a594);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0816a5c8, &param) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a5d0);
        return 1;
    }
    if (SSDsr_GetStarRecParam(dsr, param, &value) != 0) {
        if (GCFStruct_AppendStringFV(response, s_0816a604, s_08166660) != 0) {
            if (value == 0)
                internStarRec_PAL_free(value);
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a620);
            return 1;
        }
        if (GCFStruct_AppendIdentFV(response, s_0816a610, s_081688b8) != 0) {
            if (value == 0)
                internStarRec_PAL_free(value);
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a668);
            return 1;
        }
    } else {
        if (GCFStruct_AppendStringFV(response, s_0816a604, value) != 0) {
            if (value == 0)
                internStarRec_PAL_free(value);
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a620);
            return 1;
        }
        if (GCFStruct_AppendIdentFV(response, s_0816a610, s_081688c4) != 0) {
            if (value == 0)
                internStarRec_PAL_free(value);
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a668);
            return 1;
        }
    }
    if (value != 0)
        internStarRec_PAL_free(value);
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a6ac);
        return 1;
    }
    return 0;
}
