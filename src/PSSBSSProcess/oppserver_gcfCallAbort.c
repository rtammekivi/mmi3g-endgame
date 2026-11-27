/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

int oppserver_abort(struct oppserver *self, void (*cb)(void *ctx, int status), void *ctx) __asm__("FUN_081e28f4");
void oppserver_gcfAbortResp(void *resp, int result) __asm__("FUN_081c7ea0");

int oppserver_gcfCallAbort(struct oppgcf_server *instance, void *message) __asm__("FUN_081c8c00");

int oppserver_gcfCallAbort(struct oppgcf_server *instance, void *message)
{
    int ret = 0;
    int err = 2;
    struct oppgcf_resp *resp;
    struct oppgcf_handle *handle;

    do {
        OPPGCF_CHECK_SELF(instance, 879, oppgcf_msgInstNull, oppgcf_msgInstFreed, oppgcf_msgInstBad, return 1)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(message, 880, oppgcf_msgMessage, return 1)
    } while (oppgcf_busy);
    resp = oppserver_gcfRespCreate(instance->cdispatcher, message);
    if (resp == 0)
        ret = 1;
    else {
        handle = oppserver_gcfGetInstance(instance, message);
        resp->handle = handle;
        if (handle != 0 && handle->pSelf != 0 && handle == handle->pSelf)
            err = oppserver_abort(handle->ctx, oppserver_gcfAbortResp, resp);
        if (err != 0)
            oppserver_gcfAbortResp(resp, err);
    }
    return ret;
}
