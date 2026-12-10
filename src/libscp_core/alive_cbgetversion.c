#include "scp.h"

typedef struct AliveGvCall {
    int messageType;
} AliveGvCall;

typedef struct AliveGvSvc {
    void *disp;
} AliveGvSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateRespHeader(void *call, void **out);
int GCFStruct_AppendIdentFV(void *list, const char *a, const char *b);
int GCFStruct_AppendFV(void *list, void *fv);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_FreeGCFStruct(void *gcf);
int sGCFStruct_BuildPair(void *s, const char *name, const char *a, const char *b, void **out) __asm__("FUN_0002bc08");
int sAlive_CBGetVersion(AliveGvSvc *s, AliveGvCall *call) __asm__("FUN_0002c4ac");

int sAlive_CBGetVersion(AliveGvSvc *s, AliveGvCall *call)
{
    int ret = 0;
    void *list = NULL;
    void *pair = NULL;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetVersion(): invalid parameter 'pCallGCFStruct'.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(
            s->disp, "sAlive_CBGetVersion(): invalid parameter 'pCallGCFStruct->gcfheader.messageType'.");
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &list) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetVersion(): GCFStruct_CreateRespHeader() failed.");
        ret = 1;
    } else if (sGCFStruct_BuildPair(s, "def_version_list", "ID_AS", "1.1.0", &pair) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetVersion(): GCFStruct_InitListFV() failed.");
        ret = 1;
    } else if (GCFStruct_AppendFV(list, pair) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetVersion(): GCFStruct_AppendFV() failed.");
        ret = 1;
    } else if (pair = NULL, sGCFStruct_BuildPair(s, "need_version_list", NULL, NULL, &pair) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetVersion(): GCFStruct_InitListFV() failed.");
        ret = 1;
    } else if (GCFStruct_AppendFV(list, pair) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetVersion(): GCFStruct_AppendFV() failed.");
        ret = 1;
    } else if (pair = NULL, GCFStruct_AppendIdentFV(list, "getversion_error", "SSS_OK") != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetVersion(): GCFStruct_AppendIdentFV() failed.");
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(s->disp, list) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetVersion(): CDispatcher_SendGCFStruct2Router() failed.");
        ret = 1;
    }
    if (ret != 0) {
        if (pair != NULL) {
            GCFStruct_FreeFV(pair);
        }
        if (list != NULL) {
            GCFStruct_FreeGCFStruct(list);
        }
    }
    return ret;
}
