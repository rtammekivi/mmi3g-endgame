#include "scp.h"

typedef struct AliveGsCall {
    int messageType;
} AliveGsCall;

typedef struct AliveGsSvc {
    void *disp;
} AliveGsSvc;

extern const char kErrorCallList[] __asm__("d_0004f790") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateRespHeader(void *call, void **out);
int GCFStruct_AppendIdentFV(void *list, const char *a, const char *b);
int GCFStruct_FreeGCFStruct(void *gcf);
int sAlive_CBGetState(AliveGsSvc *s, AliveGsCall *call) __asm__("FUN_0002bf74");

int sAlive_CBGetState(AliveGsSvc *s, AliveGsCall *call)
{
    int ret = 0;
    void *list = NULL;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): invalid parameter 'pCallGCFStruct'.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(
            s->disp, "sAlive_CBGetState(): invalid parameter 'pCallGCFStruct->gcfheader.messageType'.");
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &list) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): GCFStruct_CreateRespHeader() failed.");
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(list, kErrorCallList, "{}") != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): GCFStruct_AppendIdentFV() failed.");
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(list, "alive_error", "ALIVE_OK") != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): GCFStruct_AppendIdentFV() failed.");
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(s->disp, list) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): CDispatcher_SendGCFStruct2Router() failed.");
        ret = 1;
    }
    if (ret != 0 && list != NULL) {
        GCFStruct_FreeGCFStruct(list);
    }
    return ret;
}
