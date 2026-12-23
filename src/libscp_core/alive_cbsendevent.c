#include "scp.h"

typedef struct AliveSvc {
    void *disp;
} AliveSvc;

typedef struct AliveEv {
    AliveSvc *svc;
    int a4;
    void *call;
} AliveEv;

static const char kAliveEvent[] __attribute__((aligned(4))) = "AliveEvent";
static const char kCreateEvnt[] __attribute__((aligned(4))) = "sAlive_CBSendEvent(): GCFStruct_CreateEvnt() failed.";
const char kErrorCallList[] __attribute__((aligned(4), visibility("hidden"))) =
    "error_call_list";
static const char kInitListFV[] __attribute__((aligned(4))) = "sAlive_CBSendEvent(): GCFStruct_InitListFV() failed.";
static const char kAppendFV[] __attribute__((aligned(4))) = "sAlive_CBSendEvent(): GCFStruct_AppendFV() failed.";
static const char kSend[] __attribute__((aligned(4))) =
    "sAlive_CBSendEvent(): CDispatcher_SendGCFStruct2Router() failed.";

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *hdr);
int GCFStruct_CreateEvnt(void *call, const char *name, void **hdr);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendFV(void *hdr, void *fv);
int GCFStruct_FreeGCFStruct(void *hdr);
int GCFStruct_FreeFV(void *fv);
int sAlive_CBSendEvent(void *timer, AliveEv *ev) __asm__("FUN_0002bda0");

int sAlive_CBSendEvent(void *timer, AliveEv *ev)
{
    void *hdr = NULL;
    void *lst = NULL;

    if (ev != NULL && ev->svc != NULL && ev->svc->disp != NULL) {
        if (GCFStruct_CreateEvnt(ev->call, kAliveEvent, &hdr) != 0) {
            CDispatcher_SendError2Router(ev->svc->disp, kCreateEvnt);
        } else if (GCFStruct_InitListFV(&lst, kErrorCallList) != 0) {
            CDispatcher_SendError2Router(ev->svc->disp, kInitListFV);
        } else if (GCFStruct_AppendFV(hdr, lst) != 0) {
            CDispatcher_SendError2Router(ev->svc->disp, kAppendFV);
        } else {
            lst = NULL;
            if (CDispatcher_SendGCFStruct2Router(ev->svc->disp, hdr) != 0) {
                CDispatcher_SendError2Router(ev->svc->disp, kSend);
            } else {
                hdr = NULL;
            }
        }
    }
    if (hdr != NULL) {
        GCFStruct_FreeGCFStruct(hdr);
    }
    if (lst != NULL) {
        GCFStruct_FreeFV(lst);
    }
    return 0;
}
