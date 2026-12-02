/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver.h"

extern const char scp_msgAcceptCb[] __asm__("s_08386c04");
extern const char scp_msgDisconnectCb[] __asm__("s_08386c44");

typedef void (*oppserver_cb)();

static inline int oppserver_listen(struct oppserver *self, const char *const address)
{
    int ret = 0;
    struct oppserver_msg msg;

chk1:
    {
        SCP_CHECK_SELF(self, 440, return 0)
    }
    if (oppserver_busy)
        goto chk1;
chk2:
    {
        SCP_CHECK_STR(address, 441, scp_msgAddrNull, scp_msgAddrEmpty, return 0)
    }
    if (oppserver_busy)
        goto chk2;
    msg.arg = (int)address;
    msg.type = 0;
    if (io_write(self->io, &msg, 0) == 1)
        ret = 1;
    return ret;
}

int oppserver_accept(const char *const address, oppserver_cb connected, void *connectedCtx, oppserver_cb start,
                     void *startCtx, oppserver_cb data, void *dataCtx, oppserver_cb complete, void *completeCtx,
                     oppserver_cb aborted, void *abortedCtx, oppserver_cb disconnected, void *disconnectedCtx)
    __asm__("FUN_081e2df4");

int oppserver_accept(const char *const address, oppserver_cb connected, void *connectedCtx, oppserver_cb start,
                     void *startCtx, oppserver_cb data, void *dataCtx, oppserver_cb complete, void *completeCtx,
                     oppserver_cb aborted, void *abortedCtx, oppserver_cb disconnected, void *disconnectedCtx)
{
    int ret = 1;
    struct oppserver *self;

chk3:
    {
        SCP_CHECK_STR(address, 167, scp_msgAddrNull, scp_msgAddrEmpty, return 2)
    }
    if (oppserver_busy)
        goto chk3;
chk4:
    {
        SCP_CHECK_PTR(connected, 168, scp_msgAcceptCb, return 2)
    }
    if (oppserver_busy)
        goto chk4;
chk5:
    {
        SCP_CHECK_PTR(disconnected, 169, scp_msgDisconnectCb, return 2)
    }
    if (oppserver_busy)
        goto chk5;
    bt_strToAddr(address);
    self = oppserver_new();
    if (self != 0) {
        bss_lock();
        if (oppserver_open(self) && oppserver_listen(self, address)) {
            self->putCtx = startCtx;
            self->dataCb = (void (*)(void *, void *, unsigned int))data;
            self->doneCb = (void (*)(void *, int, struct oppserver *))connected;
            self->dataCtx = dataCtx;
            *(char **)&self->doneCtx = (char *)connectedCtx;
            self->putCb = (void (*)(void *, int, int, int))start;
            self->cb7 = (void (*)(void *))complete;
            self->ctx7 = completeCtx;
            self->cb8 = (void (*)(void *))aborted;
            self->ctx8 = abortedCtx;
            self->closeCb = (void (*)(void *, int))disconnected;
            self->closeCtx = disconnectedCtx;
            ret = 0;
        }
        bss_unlock();
        if (ret != 0) {
            oppserver_closeIo(self);
            oppserver_delete(self);
        }
    }
    return ret;
}
