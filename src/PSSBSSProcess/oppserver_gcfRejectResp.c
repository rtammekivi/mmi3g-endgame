/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

extern const char msg_noResp[] __asm__("s_0837b140");
extern const char ident_result[] __asm__("s_0837b15c");
extern const char msg_appendFailed[] __asm__("s_0837b514");

void oppserver_gcfRejectResp(void *ctx, int result) __asm__("FUN_081c8584");

void oppserver_gcfRejectResp(void *ctx, int result)
{
    struct oppgcf_resp *resp = ctx;
    void *gcf;

    do {
        OPPGCF_CHECK_SELF(resp, 762, oppgcf_msgRespNull, oppgcf_msgRespFreed, oppgcf_msgRespBad, return)
    } while (oppgcf_busy);
    gcf = resp->gcf;
    if (gcf == 0) {
        CDispatcher_SendError2Router(resp->cdispatcher, msg_noResp);
        return;
    }
    if (GCFStruct_AppendIdentFV(gcf, ident_result, oppserver_gcfResultString(result)) != 0)
        CDispatcher_SendError2Router(resp->cdispatcher, msg_appendFailed);
    oppserver_gcfSend(resp->cdispatcher, &resp->gcf);
    oppserver_gcfHandleFree(resp->handle);
    resp->handle = 0;
    oppserver_gcfRespFree(resp);
}
