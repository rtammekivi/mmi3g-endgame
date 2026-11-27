/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

int oppserver_close(struct oppserver *self, void (*cb)(void *ctx, int status), void *ctx) __asm__("FUN_081e2bc4");
void oppserver_gcfDisconnectResp(void *resp, int result) __asm__("FUN_081c8498");

int oppserver_gcfCallClose(struct oppgcf_server *instance, void *message) __asm__("FUN_081c8b08");

int oppserver_gcfCallClose(struct oppgcf_server *instance, void *message)
{
    int ret = 0;
    int err = 2;
    struct oppgcf_resp *resp;
    struct oppgcf_handle *handle;

    do {
        OPPGCF_CHECK_SELF(instance, 954, oppgcf_msgInstNull, oppgcf_msgInstFreed, oppgcf_msgInstBad, return 1)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(message, 955, oppgcf_msgMessage, return 1)
    } while (oppgcf_busy);
    resp = oppserver_gcfRespCreate(instance->cdispatcher, message);
    if (resp == 0)
        ret = 1;
    else {
        handle = oppserver_gcfGetInstance(instance, message);
        resp->handle = handle;
        if (handle != 0 && handle->pSelf != 0 && handle == handle->pSelf)
            err = oppserver_close(handle->ctx, oppserver_gcfDisconnectResp, resp);
        if (err != 0)
            oppserver_gcfDisconnectResp(resp, err);
    }
    return ret;
}
