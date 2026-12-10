#include "scp.h"

typedef struct CfgSvcIdent {
    void *disp;
} CfgSvcIdent;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateRespHeader(void *call, void **gcf);
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value);
int GCFStruct_FreeGCFStruct(void *gcf);
int sConfigSvc_SendIdentFVResp(CfgSvcIdent *s, void *call, const char *ident, const char *value) __asm__("FUN_000107cc");

int sConfigSvc_SendIdentFVResp(CfgSvcIdent *s, void *call, const char *ident, const char *value)
{
    int ret = 0;
    void *gcf = NULL;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL || ident == NULL || value == NULL) {
        CDispatcher_SendError2Router(s->disp, "ConfigSvc_SendIdentFVResp(): invalid parameter.");
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &gcf) != 0) {
        CDispatcher_SendError2Router(s->disp, "ConfigSvc_SendIdentFVResp(): GCFStruct_CreateRespHeader() failed.");
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, ident, value) != 0) {
        CDispatcher_SendError2Router(s->disp, "ConfigSvc_SendIdentFVResp(): GCFStruct_AppendIdentFV() failed.");
        GCFStruct_FreeGCFStruct(gcf);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(s->disp, gcf) != 0) {
        CDispatcher_SendError2Router(s->disp, "ConfigSvc_SendIdentFVResp(): CDispatcher_SendGCFStruct2Router() failed.");
        GCFStruct_FreeGCFStruct(gcf);
        ret = 1;
    }
    return ret;
}
