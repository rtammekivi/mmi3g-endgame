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

int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int opp_handleDone(struct bssopp_inst *inst) __asm__("FUN_081c5bac");
int opp_handleRx(struct bssopp_inst *inst, struct bssopp_event *ev) __asm__("FUN_081c5f18");

extern const char msg_notOpened[] __asm__("s_08379d64");
extern const char msg_evConnReq[] __asm__("s_08379d88");
extern const char msg_evConnected[] __asm__("s_08379dbc");
extern const char msg_evDisconnected[] __asm__("s_08379de8");
extern const char msg_doneGetStatus[] __asm__("s_08379e14");
extern const char BSS_OPP_DISCONNECTED[] __asm__("s_08379e44");
extern const char msg_doneCreateEvnt[] __asm__("s_08379e5c");
extern const char key_handle[] __asm__("s_0837918c");
extern const char key_reason[] __asm__("s_08379e90");
extern const char BSS_DISCONNECT_REASON_REMOTE_TERMINATION[] __asm__("s_08379e98");
extern const char msg_doneAppendInt[] __asm__("s_08379ec4");
extern const char msg_doneSend[] __asm__("s_08379ef8");
extern const char msg_evData[] __asm__("s_08379f38");
extern const char msg_evFlowStop[] __asm__("s_08379f5c");
extern const char msg_evPushStart[] __asm__("s_08379f8c");
extern const char ext_vcs[] __asm__("s_08379fb8");
extern const char ext_vmg[] __asm__("s_08379fc0");
extern const char ext_vnt[] __asm__("s_08379fc8");
extern const char msg_ioWrite[] __asm__("s_08379fd0");
extern const char msg_evPushComplete[] __asm__("s_08379ff0");
extern const char msg_evPushAborted[] __asm__("s_0837a020");

static void opp_handleDisconnect(struct bssopp_inst *inst)
{
    void *evt = 0;
    int fail = 0;
    struct bssopp *m = inst->module;
    struct MsgQueueStatus st;

    if (MsgQueue_GetStatus(inst->queue, &st) != 0)
        CDispatcher_SendError2Router(m->owner, msg_doneGetStatus);
    if (st.count == 0 && inst->pending == 1) {
        opp_handleDone(inst);
        inst->pending = 0;
    }
    if (GCFStruct_CreateEvnt(inst->dest, BSS_OPP_DISCONNECTED, &evt) != 0)
        CDispatcher_SendError2Router(m->owner, msg_doneCreateEvnt);
    else {
        if (GCFStruct_AppendIntFV(evt, key_handle, inst->id) != 0
            || GCFStruct_AppendIdentFV(evt, key_reason, BSS_DISCONNECT_REASON_REMOTE_TERMINATION) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_doneAppendInt);
            fail = 1;
        } else if (CDispatcher_SendGCFStruct2Router(m->owner, evt) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_doneSend);
            fail = 1;
        }
        if (fail)
            GCFStruct_FreeGCFStruct(evt);
        evt = 0;
    }
}

int OPP_callback(struct bssopp_event *ev, void *ctx)
{
    struct bssopp_inst *inst = ctx;
    int ret = inst->rxRet;
    struct bssopp *m = inst->module;
    struct bssopp_msg msg;

    if (inst->state == 0) {
        CDispatcher_SendError2Router(m->owner, msg_notOpened);
        return ret;
    }
    switch (ev->type) {
    case 1:
        CDispatcher_SendInfo2Router(m->owner, msg_evConnReq);
        break;
    case 2:
        CDispatcher_SendInfo2Router(m->owner, msg_evConnected);
        inst->pad1 = 1;
        inst->rxRet = 1;
        inst->pushing = 0;
        break;
    case 3:
        CDispatcher_SendInfo2Router(m->owner, msg_evDisconnected);
        opp_handleDisconnect(inst);
        inst->pad1 = 0;
        break;
    case 4:
        inst->pushing++;
        CDispatcher_SendInfo2Router(m->owner, msg_evData);
        ret = opp_handleRx(inst, ev);
        break;
    case 5:
        CDispatcher_SendInfo2Router(m->owner, msg_evFlowStop);
        break;
    case 6:
        CDispatcher_SendInfo2Router(m->owner, msg_evPushStart);
        if (StarRec_PAL_strstr(ev->u.data, ext_vcs) != 0 || StarRec_PAL_strstr(ev->u.data, ext_vmg) != 0
            || StarRec_PAL_strstr(ev->u.data, ext_vnt) != 0) {
            msg.type = 2;
            if (_io_write(inst->io, &msg, 0) == -1)
                CDispatcher_SendError2Router(m->owner, msg_ioWrite);
        } else
            ret = opp_handleRx(inst, ev);
        break;
    case 7:
        CDispatcher_SendInfo2Router(m->owner, msg_evPushComplete);
        inst->pullState = 7;
        break;
    case 8:
        CDispatcher_SendInfo2Router(m->owner, msg_evPushAborted);
        inst->pullState = 8;
        break;
    }
    return ret;
}
