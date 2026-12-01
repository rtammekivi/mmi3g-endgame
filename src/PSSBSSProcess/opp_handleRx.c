/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

struct MsgQueueStatus {
    int count;
    int pad4;
    int max;
};

struct bssopp_evdata {
    char *data;
    int len;
    int size;
};

struct bssopp_event {
    int type;
    struct bssopp_evdata u;
};

struct bssopp_rx {
    char *data;
    int len;
    int type;
};

int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");
void opp_handlePullstartEvent(struct bssopp_inst *inst, struct bssopp_rx *rx) __asm__("FUN_081c59e0");
int opp_handleTx(struct bssopp_inst *inst) __asm__("FUN_081c5c74");

extern const char msg_getStatusFailed[] __asm__("s_08379be4");
extern const char msg_rxCallocFailed[] __asm__("s_08379c14");
extern const char msg_eventCallocFailed[] __asm__("s_08379c50");
extern const char msg_dataCallocFailed[] __asm__("s_08379c94");
extern const char msg_byteCallocFailed[] __asm__("s_08379cd8");
extern const char msg_sendMsgError[] __asm__("s_08379d14");
extern const char msg_queueFull[] __asm__("s_08379d40");

int opp_handleRx(struct bssopp_inst *inst, struct bssopp_event *ev) __asm__("FUN_081c5f18");

static void opp_prepareStoreEvent(struct bssopp_inst *inst, struct bssopp_rx *rx, struct bssopp_evdata *ev)
{
    rx->data = internStarRec_PAL_calloc(StarRec_PAL_strlen(ev->data) + 1, 1);
    if (rx->data == 0) {
        CDispatcher_SendError2Router(inst->module->owner, msg_eventCallocFailed);
        return;
    }
    StarRec_PAL_memcpy(rx->data, ev->data, StarRec_PAL_strlen(ev->data) + 1);
    rx->data[StarRec_PAL_strlen(ev->data)] = 0;
    rx->len = ev->size;
}

static int opp_prepareStoreData(struct bssopp_inst *inst, struct bssopp_rx *rx, struct bssopp_evdata *ev)
{
    int ret = 0;

    rx->data = internStarRec_PAL_calloc(ev->len + 1, 1);
    if (rx->data == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->module->owner, msg_dataCallocFailed);
    } else {
        StarRec_PAL_memcpy(rx->data, ev->data, ev->len);
        rx->len = ev->len;
    }
    return ret;
}

int opp_handleRx(struct bssopp_inst *inst, struct bssopp_event *ev)
{
    struct MsgQueueStatus st;
    int ret = 1;
    int kick = 0;
    struct bssopp *m = inst->module;
    int err = 0;
    struct bssopp_rx *rx;
    struct bssopp_evdata *d = &ev->u;

    if (MsgQueue_GetStatus(inst->queue, &st) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getStatusFailed);
    else if (st.count < st.max) {
        if (st.count + 6 >= st.max)
            ret = 0;
        if (st.count == 0)
            kick = 1;
        rx = internStarRec_PAL_calloc(1, 12);
        if (rx == 0)
            CDispatcher_SendError2Router(m->owner, msg_rxCallocFailed);
        else {
            rx->type = ev->type;
            if (rx->type == 6) {
                opp_prepareStoreEvent(inst, rx, d);
                if (inst->pushing == 0 && st.count == 0) {
                    inst->pushing = 1;
                    opp_handlePullstartEvent(inst, rx);
                    return ret;
                }
            } else
                err = opp_prepareStoreData(inst, rx, d);
            if (err)
                CDispatcher_SendError2Router(inst->module->owner, msg_byteCallocFailed);
            else if (MsgQueue_SendMsg(inst->queue, rx, 0) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_sendMsgError);
                internStarRec_PAL_free(rx->data);
                rx->data = 0;
                rx->len = 0;
                internStarRec_PAL_free(rx);
            }
        }
    } else
        CDispatcher_SendError2Router(m->owner, msg_queueFull);
    if (inst->pending == 1 && kick)
        opp_handleTx(inst);
    inst->rxRet = ret;
    return ret;
}
