/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_GetInteger(struct DsrMessage *msg, const char *name, int **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int SSDsr_StartRecog(struct SSDsr *dsr, const char *rules, int maxResults, int initTimeout, int maxTimeout,
    int finTimeout, const char *toFile, int last) __asm__("FUN_080e8be8");
int DSR_StartRecog(struct SSDsr *handle, struct DsrMessage *msg) __asm__("FUN_080e9248");

extern char s_08168670[], s_081683a8[], s_081686a0[], s_081686c8[], s_08168700[], s_08168730[], s_08168738[];
extern char s_08168768[], s_08168774[], s_081687a8[], s_081687b8[], s_081687f0[], s_081687fc[], s_08168830[];
extern char s_0816883c[], s_08168870[], s_08168878[], s_081688a8[], s_081688b8[], s_081688c4[], s_081688cc[];
extern char s_0816890c[];

int DSR_StartRecog(struct SSDsr *handle, struct DsrMessage *msg)
{
    const char *rules = 0;
    const char *toFile = 0;
    int *maxResults = 0;
    int *initTimeout = 0;
    int *maxTimeout = 0;
    int *finTimeout = 0;
    void *response = 0;
    struct SSDsr *dsr = handle;

    if (handle == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08168670);
        return 1;
    }
    if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(dsr->router, s_081683a8);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_081686a0);
        return 1;
    }
    if (SSDsr_SetId(dsr, msg) != 1) {
        CDispatcher_SendError2Router(dsr->router, s_081686c8);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_08168700);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_08168730, &rules) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08168738);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_08168768, &maxResults) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08168774);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_081687a8, &initTimeout) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_081687b8);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_081687f0, &maxTimeout) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_081687fc);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_08168830, &finTimeout) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816883c);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_08168870, &toFile) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_08168878);
        return 1;
    }
    if (SSDsr_StartRecog(dsr, rules, *maxResults, *initTimeout, *maxTimeout, *finTimeout, toFile, 0) != 0) {
        if (GCFStruct_AppendIdentFV(response, s_081688a8, s_081688b8) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_081688cc);
            return 1;
        }
    } else {
        if (GCFStruct_AppendIdentFV(response, s_081688a8, s_081688c4) != 0) {
            GCFStruct_FreeGCFStruct(response);
            CDispatcher_SendError2Router(dsr->router, s_081688cc);
            return 1;
        }
    }
    if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
        GCFStruct_FreeGCFStruct(response);
        CDispatcher_SendError2Router(dsr->router, s_0816890c);
        return 1;
    }
    return 0;
}
