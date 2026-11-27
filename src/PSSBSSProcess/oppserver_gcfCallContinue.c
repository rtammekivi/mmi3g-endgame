/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

int oppserver_continue(struct oppserver *self, void (*cb)(void *ctx, int status), void *ctx) __asm__("FUN_081e2a18");
void oppserver_gcfContinueResp(void *resp, int result) __asm__("FUN_081c7f78");

int oppserver_gcfCallContinue(struct oppgcf_server *instance, void *message) __asm__("FUN_081c8cf8");

int oppserver_gcfCallContinue(struct oppgcf_server *instance, void *message)
{
    int ret = 0;
    int err = 2;
    struct oppgcf_resp *resp;
    struct oppgcf_handle *handle;

    do {
        OPPGCF_CHECK_SELF(instance, 804, oppgcf_msgInstNull, oppgcf_msgInstFreed, oppgcf_msgInstBad, return 1)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(message, 805, oppgcf_msgMessage, return 1)
    } while (oppgcf_busy);
    resp = oppserver_gcfRespCreate(instance->cdispatcher, message);
    if (resp == 0)
        ret = 1;
    else {
        handle = oppserver_gcfGetInstance(instance, message);
        resp->handle = handle;
        if (handle != 0 && handle->pSelf != 0 && handle == handle->pSelf)
            err = oppserver_continue(handle->ctx, oppserver_gcfContinueResp, resp);
        if (err != 0)
            oppserver_gcfContinueResp(resp, err);
    }
    return ret;
}
