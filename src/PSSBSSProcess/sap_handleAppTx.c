/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char READ_ERROR_DEFAULT[] __asm__("s_08383c2c");
extern const char READ_ERROR_NONE[] __asm__("s_08383f80");
extern const char READ_ERROR_DATA_LEAK[] __asm__("s_08384064");
extern const char msg_no_response[] __asm__("s_08383f1c");
extern const char msg_get_status[] __asm__("s_08383f50");
extern const char msg_receive[] __asm__("s_08383f90");
extern const char msg_resume[] __asm__("s_08383fc4");
extern const char msg_encode[] __asm__("s_08383ff0");
extern const char msg_calloc[] __asm__("s_08384028");
extern const char msg_invalid_data[] __asm__("s_0838407c");
extern const char msg_append_data[] __asm__("s_083840ac");
extern const char key_data[] __asm__("s_08383d18");
extern const char str_empty[] __asm__("s_083840e8");
extern const char key_error[] __asm__("s_08383c24");

static inline int sap_io_resume(struct sap *inst)
{
    struct sap_msg msg;

    msg.type = 3;
    return _io_write(inst->io, &msg, 0) >= 0;
}

int sap_handleAppTx(struct sap *inst)
{
    void *resp = inst->pending[3];
    int ret = 0;
    struct sap_module *m = inst->module;
    const char *value = READ_ERROR_DEFAULT;
    struct sap_qmsg *qmsg = 0;
    int len = 0;
    char *buf = 0;
    int keep = 0;
    int status[3];
    const char *codec;

    if (resp == 0) {
        sap_trace(3, m, msg_no_response);
        ret = 1;
    } else if (MsgQueue_GetStatus(inst->queue, status) != 0) {
        sap_trace(3, m, msg_get_status);
    } else if (status[0] == 0) {
        if (inst->f12 == 1)
            keep = 1;
        else
            value = READ_ERROR_NONE;
    } else if (MsgQueue_ReceiveMsg(inst->queue, &qmsg) != 0) {
        sap_trace(3, m, msg_receive);
    } else {
        if (status[0] + 2 < status[2] && inst->f60 == 0 && inst->f12 == 1) {
            if (!sap_io_resume(inst))
                sap_trace(3, m, msg_resume);
            else
                inst->f60 = 1;
        }
        if (qmsg != 0) {
            codec = inst->rcodec;
            if (StarRec_StrCodecMgrEncode(m->codec, codec, qmsg->data, qmsg->len, 0, &len) != 0) {
                sap_trace(3, m, msg_encode);
            } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
                sap_trace(3, m, msg_calloc);
            } else if (StarRec_StrCodecMgrEncode(m->codec, codec, qmsg->data, qmsg->len, buf, &len) != 0) {
                sap_trace(3, m, msg_encode);
                internStarRec_PAL_free(buf);
                buf = 0;
            } else if (len - 1 != StarRec_PAL_strlen(buf)) {
                value = READ_ERROR_DATA_LEAK;
            } else {
                value = READ_ERROR_NONE;
            }
            internStarRec_PAL_free(qmsg->data);
            qmsg->data = 0;
            qmsg->len = 0;
            internStarRec_PAL_free(qmsg);
            qmsg = 0;
        } else {
            sap_trace(3, m, msg_invalid_data);
        }
    }
    if (resp != 0 && !keep) {
        if (buf != 0) {
            if (GCFStruct_AppendStringFV(resp, key_data, buf) != 0)
                sap_trace(3, m, msg_append_data);
            internStarRec_PAL_free(buf);
        } else {
            if (GCFStruct_AppendStringFV(resp, key_data, str_empty) != 0)
                sap_trace(3, m, msg_append_data);
        }
        ret = sap_sendGCFResp(m, resp, key_error, value);
        resp = 0;
        inst->pending[3] = resp;
    }
    return ret;
}
