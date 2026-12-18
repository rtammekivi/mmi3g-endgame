#include "scp.h"

typedef struct MonitorSvc {
    void *disp;
} MonitorSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateRespHeader(void *call, void **out);
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value);
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value);
int GCFStruct_FreeGCFStruct(void *gcf);
int monitorSvcSendFVResp(MonitorSvc *s, void *msg, const char *ident, const char *value, const char *strIdent,
                         const char *strValue) __asm__("FUN_0001afb0");

int monitorSvcSendFVResp(MonitorSvc *s, void *msg, const char *ident, const char *value, const char *strIdent,
                         const char *strValue)
{
    int ret = 0;
    void *resp = NULL;
    int rc = 0;

    if (s == NULL) {
        ret = 1;
    } else if (msg == NULL || ident == NULL || value == NULL) {
        CDispatcher_SendError2Router(s->disp, "monitorSvcSendFVResp(): invalid parameter.");
        ret = 1;
    } else {
        if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(s->disp, "monitorSvcSendFVResp(): GCFStruct_CreateRespHeader() failed.");
            ret = 1;
        } else if (GCFStruct_AppendIdentFV(resp, ident, value) != 0) {
            CDispatcher_SendError2Router(s->disp, "monitorSvcSendFVResp(): GCFStruct_AppendIdentFV() failed.");
            rc = GCFStruct_FreeGCFStruct(resp);
            ret = 1;
        } else if (strIdent != NULL && strValue != NULL && GCFStruct_AppendStringFV(resp, strIdent, strValue) != 0) {
            CDispatcher_SendError2Router(s->disp, "monitorSvcSendFVResp(): GCFStruct_AppendStringFV() failed.");
            rc = GCFStruct_FreeGCFStruct(resp);
            ret = 1;
        }
        if (ret == 0 && CDispatcher_SendGCFStruct2Router(s->disp, resp) != 0) {
            CDispatcher_SendError2Router(s->disp, "monitorSvcSendFVResp(): CDispatcher_SendGCFStruct2Router() failed.");
            rc = GCFStruct_FreeGCFStruct(resp);
            ret = 1;
        }
    }
    if (rc != 0) {
        ret = 1;
    }
    return ret;
}
