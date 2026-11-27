/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

extern const char ident_address[] __asm__("s_0837b5f8");
extern const char msg_missingAddress[] __asm__("s_0837b600");

typedef void (*oppgcf_cb)();

int oppserver_accept(const char *address, oppgcf_cb connected, void *connectedCtx, oppgcf_cb start, void *startCtx,
                     oppgcf_cb data, void *dataCtx, oppgcf_cb complete, void *completeCtx, oppgcf_cb aborted,
                     void *abortedCtx, oppgcf_cb disconnected, void *disconnectedCtx) __asm__("FUN_081e2df4");
void oppserver_gcfConnectResp(struct oppgcf_resp *resp, unsigned result, void *ctx) __asm__("FUN_081c8750");
void oppserver_gcfPushData(struct oppgcf_handle *handle, const char *data, int length) __asm__("FUN_081c79f0");
void oppserver_gcfPushComplete(struct oppgcf_handle *handle) __asm__("FUN_081c791c");
void oppserver_gcfPushStart(struct oppgcf_handle *handle, const char *name, const char *type, int length) __asm__("FUN_081c7b8c");
void oppserver_gcfPushAborted(struct oppgcf_handle *handle) __asm__("FUN_081c7848");
void oppserver_gcfDisconnected(struct oppgcf_handle *handle) __asm__("FUN_081c8670");

int oppserver_gcfCallAccept(struct oppgcf_server *instance, void *message) __asm__("FUN_081c8f10");

int oppserver_gcfCallAccept(struct oppgcf_server *instance, void *message)
{
    int ret = 0;
    int err = 2;
    const char *address = 0;
    struct oppgcf_resp *resp;
    struct oppgcf_handle *handle;

    do {
        OPPGCF_CHECK_SELF(instance, 401, oppgcf_msgInstNull, oppgcf_msgInstFreed, oppgcf_msgInstBad, return 1)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(message, 402, oppgcf_msgMessage, return 1)
    } while (oppgcf_busy);
    resp = oppserver_gcfRespCreate(instance->cdispatcher, message);
    if (resp == 0)
        ret = 1;
    else {
        handle = oppserver_gcfHandleCreate(instance, *((struct gcf_header *)message)->src_addr);
        resp->handle = handle;
        if (handle == 0)
            err = 1;
        else if (GCFStruct_GetString(message, ident_address, &address) != 0)
            CDispatcher_SendError2Router(instance->cdispatcher, msg_missingAddress);
        else
            err = oppserver_accept(address, (oppgcf_cb)oppserver_gcfConnectResp, resp,
                                   (oppgcf_cb)oppserver_gcfPushStart, resp->handle,
                                   (oppgcf_cb)oppserver_gcfPushData, resp->handle,
                                   (oppgcf_cb)oppserver_gcfPushComplete, resp->handle,
                                   (oppgcf_cb)oppserver_gcfPushAborted, resp->handle,
                                   (oppgcf_cb)oppserver_gcfDisconnected, resp->handle);
        if (err != 0)
            oppserver_gcfConnectResp(resp, err, 0);
    }
    return ret;
}
