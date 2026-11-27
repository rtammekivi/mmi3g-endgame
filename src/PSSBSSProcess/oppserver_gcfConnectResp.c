/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

extern const char msg_noResp[] __asm__("s_0837b140");
extern const char ident_result[] __asm__("s_0837b15c");
extern const char msg_appendFailed[] __asm__("s_0837abec");
extern const char ident_handle[] __asm__("s_0837abe4");
extern const char msg_invalidHandle[] __asm__("s_0837b568");

void oppserver_gcfConnectResp(struct oppgcf_resp *resp, unsigned result, void *ctx) __asm__("FUN_081c8750");

void oppserver_gcfConnectResp(struct oppgcf_resp *resp, unsigned result, void *ctx)
{
    void *gcf;
    struct oppgcf_handle *handle;

    do {
        OPPGCF_CHECK_SELF(resp, 454, oppgcf_msgRespNull, oppgcf_msgRespFreed, oppgcf_msgRespBad, return)
    } while (oppgcf_busy);
    gcf = resp->gcf;
    if (gcf == 0) {
        CDispatcher_SendError2Router(resp->cdispatcher, msg_noResp);
        return;
    }
    if (GCFStruct_AppendIdentFV(gcf, ident_result, oppserver_gcfResultString(result)) != 0)
        CDispatcher_SendError2Router(resp->cdispatcher, msg_appendFailed);
    if (GCFStruct_AppendIntFV(resp->gcf, ident_handle, resp->handle->id + 1) != 0)
        CDispatcher_SendError2Router(resp->cdispatcher, msg_appendFailed);
    oppserver_gcfSend(resp->cdispatcher, &resp->gcf);
    handle = resp->handle;
    if (handle == 0 || handle->pSelf == 0 || handle != handle->pSelf)
        CDispatcher_SendError2Router(resp->cdispatcher, msg_invalidHandle);
    else if (result == 0)
        handle->ctx = ctx;
    else {
        oppserver_gcfHandleFree(handle);
        resp->handle = 0;
    }
    oppserver_gcfRespFree(resp);
}
