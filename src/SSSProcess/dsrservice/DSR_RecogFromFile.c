/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_GetInteger(struct DsrMessage *msg, const char *name, int **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendFV(void *msg, void *fv);
int GCFStruct_FreeFV(void *fv);
int SSDsr_RecogFromFile(const char *rules, int max_results, int init_timeout, int max_timeout, int fin_timeout,
    const char *file, struct SSDsr *dsr) __asm__("FUN_080ea6c0");
int DSR_RecogFromFile(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080eaea0");

extern char s_08168730[], s_08168768[], s_081687a8[], s_081687f0[], s_08168830[], s_081688b8[], s_081699cc[];
extern char s_08169a6c[], s_08169b4c[], s_08169ca0[], s_08169cd0[], s_08169d20[], s_08169d5c[], s_08169d8c[];
extern char s_08169dcc[], s_08169df4[], s_08169e30[], s_08169e60[], s_08169e94[], s_08169ecc[], s_08169f04[];
extern char s_08169f3c[], s_08169f74[], s_08169f80[], s_08169fb8[], s_0816a004[], s_0816a048[], s_0816a094[];
extern char s_0816a0d8[], s_0816a0e8[], s_0816a12c[], s_0816a160[], s_0816a190[];

int DSR_RecogFromFile(struct SSDsr *handle, struct DsrMessage *msg)
{
    const char *rules = 0;
    const char *file = 0;
    int *max_results = 0;
    int *init_timeout = 0;
    int *max_timeout = 0;
    int *fin_timeout = 0;
    void *fv = 0;
    void *response = 0;
    struct SSDsr *dsr = handle;
    int err;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08169ca0);
        return 1;
    }
    if (dsr->audioLock == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08169cd0);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_08169b4c);
    if (msg->type == 3) {
        if (StarRec_PAL_MutexWait(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08169d20);
        if (SSDsr_HandleTimeout(dsr) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_08169d5c);
            if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08169d8c);
            return 1;
        }
        if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08169d8c);
        return 0;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_08169dcc);
        return 1;
    }
    if (SSDsr_SetId(dsr, msg) != 1) {
        CDispatcher_SendError2Router(dsr->router, s_08169df4);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_08169e30);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_08168730, &rules) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08169e60);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_08168768, &max_results) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08169e94);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_081687a8, &init_timeout) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08169ecc);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_081687f0, &max_timeout) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08169f04);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_08168830, &fin_timeout) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08169f3c);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_08169f74, &file) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08169f80);
        return 1;
    }
    if (StarRec_PAL_MutexWait(dsr->respLock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08169fb8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169b4c);
        CDispatcher_SendError2Router(dsr->router, s_0816a004);
        return 1;
    }
    err = SSDsr_RecogFromFile(rules, *max_results, *init_timeout, *max_timeout, *fin_timeout, file, dsr);
    if (err != 0) {
        if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816a048, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169b4c);
            CDispatcher_SendError2Router(dsr->router, s_0816a094);
        }
        if (GCFStruct_AppendIdentFV(response, s_0816a0d8, s_081688b8) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a0e8);
            return 1;
        }
        if (GCFStruct_InitListFV(&fv, s_081699cc) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a12c);
            return 1;
        }
        if (GCFStruct_AppendFV(response, fv) != 0) {
            GCFStruct_FreeGCFStruct(response);
            GCFStruct_FreeFV(fv);
            CDispatcher_SendError2Router(dsr->router, s_0816a160);
            return 1;
        }
        if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_0816a190);
            return 1;
        }
        goto done;
    }
    if (dsr->response != 0) {
        GCFStruct_FreeGCFStruct(dsr->response);
        dsr->response = 0;
        CDispatcher_SendError2Router(dsr->router, s_08169a6c);
        if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816a048, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169b4c);
            CDispatcher_SendError2Router(dsr->router, s_0816a094);
        }
        return 1;
    }
    if (GCFStruct_AppendIdentFV(response, s_0816a0d8, s_081688b8) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816a0e8);
        if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816a048, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08169b4c);
            CDispatcher_SendError2Router(dsr->router, s_0816a094);
        }
        return 1;
    }
    dsr->response = response;
    response = 0;
    if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816a048, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08169b4c);
        CDispatcher_SendError2Router(dsr->router, s_0816a094);
    }
done:
    return 0;
}
