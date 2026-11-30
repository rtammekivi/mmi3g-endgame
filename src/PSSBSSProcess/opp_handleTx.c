/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

struct MsgQueueStatus {
    int count;
    int pad4;
    int max;
};

struct bssopp_rx {
    char *data;
    int len;
    int type;
};

struct opp_codec {
    const char *name;
    int pad[2];
};

int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int StarRec_PAL_MsgQueueReceive(void *q, struct bssopp_rx **msg) __asm__("FUN_08047adc");
void opp_handlePullstartEvent(struct bssopp_inst *inst, struct bssopp_rx *rx) __asm__("FUN_081c59e0");

extern struct opp_codec opp_codecs[] __asm__("d_083b6028");
extern const char msg_getStatusFailed[] __asm__("s_083799e0");
extern const char msg_noData[] __asm__("s_08379a10");
extern const char msg_receiveFailed[] __asm__("s_08379a34");
extern const char msg_noMoreData[] __asm__("s_08379a64");
extern const char msg_encodeFailed[] __asm__("s_08379a8c");
extern const char msg_callocFailed[] __asm__("s_08379ac4");
extern const char key_data[] __asm__("s_08379900");
extern const char key_order[] __asm__("s_08379908");
extern const char msg_appendFailed[] __asm__("s_08379afc");
extern const char key_error[] __asm__("s_0837994c");
extern const char READ_ERROR_DATA_LEAK[] __asm__("s_08379b34");
extern const char msg_leakSendFailed[] __asm__("s_08379b4c");
extern const char READ_ERROR_NONE[] __asm__("s_08379954");
extern const char msg_noneSendFailed[] __asm__("s_08379b7c");
extern const char msg_invalid[] __asm__("s_08379bb4");

int opp_handleDone(struct bssopp_inst *inst) __asm__("FUN_081c5bac");

int opp_handleTx(struct bssopp_inst *inst) __asm__("FUN_081c5c74");

int opp_handleTx(struct bssopp_inst *inst)
{
    int ret = 0;
    struct MsgQueueStatus st;
    struct bssopp_rx *rx = 0;
    struct bssopp_msg msg;
    int len = 0;
    void *resp = inst->calls[4];
    struct bssopp *m = inst->module;
    const char *codec;
    char *buf;

    if (MsgQueue_GetStatus(inst->queue, &st) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_getStatusFailed);
        ret = 1;
    }
    if (st.count == 0) {
        if (inst->pad1 == 0)
            return opp_handleDone(inst);
        CDispatcher_SendInfo2Router(m->owner, msg_noData);
    } else if (StarRec_PAL_MsgQueueReceive(inst->queue, &rx) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_receiveFailed);
        ret = 1;
    } else {
        if (st.count + 6 < st.max && inst->rxRet == 0 && inst->pad1 == 1) {
            msg.type = 3;
            _io_write(inst->io, &msg, 0);
            inst->rxRet = 1;
        }
        if (rx != 0) {
            if (rx->type != 4) {
                opp_handlePullstartEvent(inst, rx);
                if (MsgQueue_GetStatus(inst->queue, &st) != 0) {
                    CDispatcher_SendError2Router(m->owner, msg_getStatusFailed);
                    return 1;
                }
                if (st.count > 0) {
                    if (StarRec_PAL_MsgQueueReceive(inst->queue, &rx) != 0) {
                        CDispatcher_SendError2Router(m->owner, msg_receiveFailed);
                        return 1;
                    }
                } else {
                    CDispatcher_SendInfo2Router(m->owner, msg_noMoreData);
                    return ret;
                }
            }
                codec = opp_codecs[inst->codec].name;
            if (StarRec_StrCodecMgrEncode(m->codec, codec, rx->data, rx->len, 0, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_encodeFailed);
                ret = 1;
            } else if ((buf = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                CDispatcher_SendError2Router(m->owner, msg_callocFailed);
                ret = 1;
            } else if (StarRec_StrCodecMgrEncode(m->codec, codec, rx->data, rx->len, buf, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_encodeFailed);
                internStarRec_PAL_free(buf);
                ret = 1;
            } else {
                if (GCFStruct_AppendStringFV(resp, key_data, buf) != 0
                    || GCFStruct_AppendIntFV(resp, key_order, inst->order++) != 0) {
                    CDispatcher_SendError2Router(m->owner, msg_appendFailed);
                    ret = 1;
                } else if (len - 1 != StarRec_PAL_strlen(buf)) {
                    if (opp_sendGCFResp(&m->owner, resp, key_error, READ_ERROR_DATA_LEAK) != 0) {
                        CDispatcher_SendError2Router(m->owner, msg_leakSendFailed);
                        ret = 1;
                    }
                } else if (opp_sendGCFResp(&m->owner, resp, key_error, READ_ERROR_NONE) != 0) {
                    CDispatcher_SendError2Router(m->owner, msg_noneSendFailed);
                    ret = 1;
                } else
                    inst->pending = 0;
                internStarRec_PAL_free(buf);
            }
            if (ret)
                GCFStruct_FreeGCFStruct(resp);
            inst->calls[4] = 0;
            internStarRec_PAL_free(rx->data);
            rx->data = 0;
            rx->len = 0;
            internStarRec_PAL_free(rx);
            rx = 0;
        } else {
            CDispatcher_SendError2Router(m->owner, msg_invalid);
            ret = 1;
        }
    }
    return ret;
}
