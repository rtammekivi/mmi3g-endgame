#include "scp.h"

typedef struct ISCoreEl {
    void *disp;
    int a4;
    int a8;
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
} ISCoreEl;

typedef struct ISCall {
    int messageType;
} ISCall;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_CreateRespHeader(ISCall *call, void **hdr);
int GCFStruct_FreeGCFStruct(void *hdr);
int GCFStruct_FreeFV(void *fv);
int sISCore_GetSpecCheckListFV(ISCoreEl *c, const char *name, int kind, void **list) __asm__("FUN_0002d8b0");
int sISCore_SendListFVResp(ISCoreEl *c, void *hdr, const char *name, void *list, const char *resp, int code)
    __asm__("FUN_0002d988");
int sISCore_CBGetWarningList(ISCoreEl *c, ISCall *call) __asm__("FUN_0002ece8");

int sISCore_CBGetWarningList(ISCoreEl *c, ISCall *call)
{
    int ret = 0;
    int code = 0;
    void *hdr = NULL;
    void *list = NULL;
    register ISCoreEl *q __asm__("r4") = c;
    ISCoreEl *p;

    p = q;
    if (q == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(q->disp, "sISCore_CBGetWarningList(): invalid parameter.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(q->disp, "sISCore_CBGetWarningList(): invalid parameter.");
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &hdr) != 0) {
        CDispatcher_SendError2Router(p->disp, "sISCore_CBGetWarningList(): GCFStruct_CreateRespHeader() failed.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(p->mutex) != 0) {
        CDispatcher_SendError2Router(p->disp, "sISCore_CBGetWarningList(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else {
        if (p->state != 4) {
            CDispatcher_SendError2Router(p->disp, "sISCore_CBGetWarningList(): invalid state.");
            ret = 1;
            code = 2;
        } else if (sISCore_GetSpecCheckListFV(p, "warning_list", 2, &list) != 0) {
            CDispatcher_SendError2Router(p->disp, "sISCore_CBGetWarningList(): sISCore_GetSpecCheckListFV() failed.");
            ret = 1;
            code = 7;
        }
        if (hdr != NULL) {
            if (sISCore_SendListFVResp(p, hdr, "warning_list", list, "getwarninglist_error", code) != 0) {
                CDispatcher_SendError2Router(p->disp, "sISCore_CBGetWarningList(): sISCore_SendListFVResp() failed.");
                ret = 1;
            } else {
                hdr = NULL;
                list = NULL;
            }
        }
        if (StarRec_PAL_MutexSignal(p->mutex) != 0) {
            CDispatcher_SendError2Router(p->disp, "sISCore_CBGetWarningList(): StarRec_PAL_MutexSignal() failed.");
            ret = 1;
        }
    }
    if (ret != 0) {
        if (hdr != NULL) {
            GCFStruct_FreeGCFStruct(hdr);
        }
        if (list != NULL) {
            GCFStruct_FreeFV(list);
        }
    }
    return ret;
}
