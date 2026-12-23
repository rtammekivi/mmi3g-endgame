#include "scp.h"

typedef struct SCFService {
    void *disp;
} SCFService;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateRespHeader(void *call, void **hdr);
int GCFStruct_AppendFV(void *gcf, void *fv);
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *text);
int GCFStruct_FreeGCFStruct(void *gcf);
int StarRec_LL_getFirst(void *ll, void *item);
int StarRec_LL_getNext(void *ll, void *item);
int sSCFService_SendGCFResp(SCFService *s, void *call, const char *ident, const char *text, void *list)
    __asm__("FUN_000257c8");

int sSCFService_SendGCFResp(SCFService *s, void *call, const char *ident, const char *text, void *list)
{
    int ret = 0;
    void *hdr = NULL;
    void *fv = NULL;
    int rc;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL || ident == NULL || text == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_SendGCFResp(): invalid parameter.");
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &hdr) != 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_SendGCFResp(): GCFStruct_CreateRespHeader() failed.");
        ret = 1;
    } else {
        if (list != NULL) {
            rc = StarRec_LL_getFirst(list, &fv);
            if (rc != 0) {
                if (rc != 3) {
                    CDispatcher_SendError2Router(s->disp, "sSCFService_SendGCFResp(): StarRec_LL_getFirst() failed.");
                    ret = 1;
                    GCFStruct_FreeGCFStruct(hdr);
                }
            } else {
                do {
                    if (GCFStruct_AppendFV(hdr, fv) != 0) {
                        CDispatcher_SendError2Router(s->disp, "sSCFService_SendGCFResp(): GCFStruct_AppendFV() failed.");
                        GCFStruct_FreeGCFStruct(hdr);
                        ret = 1;
                    } else {
                        rc = StarRec_LL_getNext(list, &fv);
                        if (rc != 0 && rc != 3) {
                            CDispatcher_SendError2Router(s->disp,
                                                         "sSCFService_SendGCFResp(): StarRec_LL_getNext() failed.");
                            GCFStruct_FreeGCFStruct(hdr);
                            ret = 1;
                        }
                    }
                } while (rc == 0 && ret == 0);
            }
        }
        if (ret == 0) {
            if (GCFStruct_AppendIdentFV(hdr, ident, text) != 0) {
                CDispatcher_SendError2Router(s->disp, "sSCFService_SendGCFResp(): GCFStruct_AppendIdentFV() failed.");
                GCFStruct_FreeGCFStruct(hdr);
                ret = 1;
            } else if (CDispatcher_SendGCFStruct2Router(s->disp, hdr) != 0) {
                CDispatcher_SendError2Router(s->disp,
                                             "sSCFService_SendGCFResp(): CDispatcher_SendGCFStruct2Router() failed.");
                GCFStruct_FreeGCFStruct(hdr);
                ret = 1;
            }
        }
    }
    return ret;
}
