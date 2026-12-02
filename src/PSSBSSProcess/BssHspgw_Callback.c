/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

struct BssHspgwEvent {
    int type;
    union {
        unsigned int reason;
        struct {
            void *data;
            int len;
        } rx;
    } u;
};

extern const char s_ok[] __asm__("s_0836eeec");
extern const char key_handle[] __asm__("s_0836ed24");
extern const char key_result[] __asm__("s_0836ee6c");
extern const char s_errDefault[] __asm__("s_0836ee74");
extern const char key_error[] __asm__("s_0836ee3c");
extern const char s_readErrNone[] __asm__("s_0836ee94");
extern const char s_writeErrNone[] __asm__("s_0836eefc");
extern const char s_writeErrDefault[] __asm__("s_0836ee58");
extern const char s_reasonRemote[] __asm__("s_0836ef10");
extern const char s_reasonLinkLoss[] __asm__("s_0836ef3c");
extern const char s_reasonLocal[] __asm__("s_0836ef5c");
extern const char s_reasonOther[] __asm__("s_0836ef84");
extern const char s_disconnected[] __asm__("s_0836efa0");
extern const char key_reason[] __asm__("s_0836efb8");
extern const char s_connectedSco[] __asm__("s_0836efc0");
extern const char s_disconnectedSco[] __asm__("s_0836efd8");

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int BssHspgw_IoRead(struct BssHspgwConn *c) __asm__("FUN_081b84ec");

int BssHspgw_Callback(struct BssHspgwEvent *ev, struct BssHspgwConn *c) __asm__("FUN_081b8e08");

static void Disconnected(struct BssHspgwConn *c, struct BssHspgwEvent *ev)
{
    BssHspgw_RespondCall(c, 6, key_error, s_readErrNone);
    if (c->entry[7] != 0)
        BssHspgw_RespondCall(c, 7, key_error, s_writeErrNone);
    if (ev->type == 5) {
        if (c->entry[3] != 0)
            BssHspgw_RespondCall(c, 3, key_result, s_ok);
        else if (c->entry[1] != 0)
            BssHspgw_RespondCall(c, 1, key_result, s_ok);
        else if (c->entry[0] != 0)
            BssHspgw_RespondCall(c, 0, key_result, s_errDefault);
        else {
            void *evt = 0;
            const char *reason;

            switch (ev->u.reason) {
            case 19:
                reason = s_reasonRemote;
                break;
            case 8:
                reason = s_reasonLinkLoss;
                break;
            case 22:
                reason = s_reasonLocal;
                break;
            default:
                reason = s_reasonOther;
                break;
            }
            if (GCFStruct_CreateEvnt(c->dest, s_disconnected, &evt) == 0) {
                GCFStruct_AppendIntFV(evt, key_handle, c->id);
                BssHspgw_SendGCFResp(c->module, evt, key_reason, reason);
            }
            evt = 0;
        }
    }
    io_close(c->io);
    internStarRec_PAL_free(c->dest);
    BssHspgw_ClearQueue(c);
    BssHspgw_ConnReset(c);
}

static void DataReceived(struct BssHspgwConn *c, struct BssHspgwEvent *ev)
{
    int fail;
    int flow = 1;
    int pending = 0;
    void *data = ev->u.rx.data;
    int len = ev->u.rx.len;
    int st[3];
    struct BssHspgwQMsg *msg;
    void *(*cal)(unsigned int, unsigned int);

    if (MsgQueue_GetStatus(c->queue, st) == 0 && st[0] < st[2]) {
        if (st[0] + 2 >= st[2])
            flow = 0;
        if (st[0] == 0)
            pending = 1;
        cal = internStarRec_PAL_calloc;
        msg = cal(1, 8);
        if (msg != 0) {
            fail = 0;
            msg->data = cal(len, 1);
            if (msg->data == 0)
                fail = 1;
            else {
                StarRec_PAL_memcpy(msg->data, data, len);
                msg->len = len;
                __asm__ volatile ("" : : "r" (cal));
            }
            if (fail) {
                internStarRec_PAL_free(msg);
                __asm__ volatile ("" : : "r" (cal));
            }
            else if (MsgQueue_SendMsg(c->queue, msg, 0) != 0) {
                internStarRec_PAL_free(msg->data);
                msg->data = 0;
                msg->len = 0;
                internStarRec_PAL_free(msg);
                __asm__ volatile ("" : : "r" (cal));
            }
        }
    }
    if (c->entry[6] != 0 & pending == 1)
        BssHspgw_IoRead(c);
    c->f48 = flow;
}

int BssHspgw_Callback(struct BssHspgwEvent *ev, struct BssHspgwConn *c)
{
    const char *res;

    if (c == 0)
        return 1;
    if (c->used == 0)
        return 1;
    switch (ev->type) {
    case 2:
        res = s_ok;
        if (ev->type == 2) {
            if (c->entry[2] != 0) {
                GCFStruct_AppendIntFV(c->entry[2], key_handle, c->id);
                BssHspgw_RespondCall(c, 2, key_result, res);
            } else if (c->entry[0] != 0) {
                GCFStruct_AppendIntFV(c->entry[0], key_handle, c->id);
                BssHspgw_RespondCall(c, 0, key_result, res);
            }
        }
        c->connected = 1;
        c->f48 = 1;
        break;
    case 3:
        if (c->connected == 0 && ev->type == 3 && c->entry[0] != 0) {
            GCFStruct_AppendIntFV(c->entry[0], key_handle, 0);
            BssHspgw_RespondCall(c, 0, key_result, s_errDefault);
            io_close(c->io);
            internStarRec_PAL_free(c->dest);
            BssHspgw_ClearQueue(c);
            BssHspgw_ConnReset(c);
        }
        c->connected = 0;
        break;
    case 5:
        Disconnected(c, ev);
        c->connected = 0;
        break;
    case 6:
        BssHspgw_RespondCall(c, 7, key_error, s_writeErrNone);
        break;
    case 7:
        BssHspgw_RespondCall(c, 7, key_error, s_writeErrDefault);
        break;
    case 8:
        DataReceived(c, ev);
        break;
    case 10:
        if (ev->type == 10) {
            if (c->entry[4] != 0)
                BssHspgw_RespondCall(c, 4, key_result, s_ok);
            else {
                void *evt = 0;

                if (GCFStruct_CreateEvnt(c->dest, s_connectedSco, &evt) == 0) {
                    GCFStruct_AppendIntFV(evt, key_handle, c->id);
                    if (CDispatcher_SendGCFStruct2Router((void *)((struct BssHspgwInst *)c->module)->f0, evt) != 0)
                        GCFStruct_FreeGCFStruct(evt);
                }
                evt = 0;
            }
        }
        break;
    case 12:
        if (ev->type == 12) {
            if (c->entry[5] != 0)
                BssHspgw_RespondCall(c, 5, key_result, s_ok);
            else {
                void *evt = 0;

                if (GCFStruct_CreateEvnt(c->dest, s_disconnectedSco, &evt) == 0) {
                    GCFStruct_AppendIntFV(evt, key_handle, c->id);
                    if (CDispatcher_SendGCFStruct2Router((void *)((struct BssHspgwInst *)c->module)->f0, evt) != 0)
                        GCFStruct_FreeGCFStruct(evt);
                }
                evt = 0;
            }
        }
        break;
    case 11:
        if (ev->type == 11 && c->entry[4] != 0)
            BssHspgw_RespondCall(c, 4, key_result, s_errDefault);
        break;
    }
    return c->f48;
}
