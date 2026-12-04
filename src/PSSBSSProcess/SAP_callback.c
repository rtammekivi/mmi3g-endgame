/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char key_handle[] __asm__("s_08383924");
extern const char key_error[] __asm__("s_08383c24");
extern const char key_result[] __asm__("s_08383c54");
extern const char key_reason[] __asm__("s_08384c58");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_08383c40");
extern const char WRITE_ERROR_NONE[] __asm__("s_08384adc");
extern const char READ_ERROR_NONE[] __asm__("s_08383f80");
extern const char BSS_SAP_OK[] __asm__("s_08384288");
extern const char BSS_SAP_ERROR_DEFAULT[] __asm__("s_08383c5c");
extern const char BSS_SAP_ERROR_RFCOMM[] __asm__("s_0838491c");
extern const char BSS_SAP_DISCONNECTED[] __asm__("s_08384bbc");
extern const char REASON_REMOTE_TERMINATION[] __asm__("s_08384b2c");
extern const char REASON_LINK_LOSS[] __asm__("s_08384b58");
extern const char REASON_LOCAL_TERMINATION[] __asm__("s_08384b78");
extern const char REASON_OTHER[] __asm__("s_08384ba0");
extern const char msg_invalid_handle[] __asm__("s_083847b8");
extern const char msg_not_opened[] __asm__("s_083847d8");
extern const char msg_connected[] __asm__("s_08384800");
extern const char msg_connect_context[] __asm__("s_08384830");
extern const char msg_connect_no_call[] __asm__("s_08384868");
extern const char msg_connect_append[] __asm__("s_083848b0");
extern const char msg_connect_error[] __asm__("s_083848e8");
extern const char msg_connect_error_context[] __asm__("s_08384934");
extern const char msg_connect_error_no_call[] __asm__("s_08384974");
extern const char msg_connect_error_append[] __asm__("s_083849c8");
extern const char msg_connect_error_close[] __asm__("s_08384a04");
extern const char msg_connect_error_connected[] __asm__("s_08384a34");
extern const char msg_disconnected[] __asm__("s_08384a78");
extern const char msg_disconnect_send[] __asm__("s_08384aa8");
extern const char msg_disconnect_context[] __asm__("s_08384af0");
extern const char msg_disconnect_create[] __asm__("s_08384bd4");
extern const char msg_disconnect_append[] __asm__("s_08384c0c");
extern const char msg_disconnect_close[] __asm__("s_08384c60");
extern const char msg_data_sent[] __asm__("s_08384c8c");
extern const char msg_data_send_error[] __asm__("s_08384cbc");
extern const char msg_data_received[] __asm__("s_08384cf0");
extern const char msg_rx_status[] __asm__("s_08384d24");
extern const char msg_rx_calloc[] __asm__("s_08384d54");
extern const char msg_store_calloc[] __asm__("s_08384d90");
extern const char msg_rx_store[] __asm__("s_08384dd4");
extern const char msg_rx_send[] __asm__("s_08384e08");
extern const char msg_rx_full[] __asm__("s_08384e38");
extern const char msg_xoff[] __asm__("s_08384e60");
extern const char msg_invalid[] __asm__("s_08384e88");
extern const char msg_unknown[] __asm__("s_08384eb4");

static inline void sap_handleConnect(struct sap_event *ev, struct sap *inst)
{
    if (ev->type != 1) {
        sap_trace(3, inst->module, msg_connect_context);
    } else if (inst->pending[1] == 0) {
        sap_trace(3, inst->module, msg_connect_no_call);
    } else {
        if (GCFStruct_AppendIntFV(inst->pending[1], key_handle, inst->id) != 0)
            sap_trace(3, inst->module, msg_connect_append);
        sap_terminateCall(inst, 1, key_result, BSS_SAP_OK);
    }
}

static inline void sap_handleConnectError(struct sap_event *ev, struct sap *inst)
{
    const char *value;

    if (ev->u.arg == 19)
        value = BSS_SAP_ERROR_RFCOMM;
    else
        value = BSS_SAP_ERROR_DEFAULT;
    if (ev->type != 2) {
        sap_trace(3, inst->module, msg_connect_error_context);
    } else if (inst->pending[1] == 0) {
        sap_trace(3, inst->module, msg_connect_error_no_call);
    } else {
        if (GCFStruct_AppendIntFV(inst->pending[1], key_handle, 0) != 0)
            sap_trace(3, inst->module, msg_connect_error_append);
        sap_terminateCall(inst, 1, key_result, value);
        if (_io_close(inst->io) != 0)
            sap_trace(3, inst->module, msg_connect_error_close);
        internStarRec_PAL_free(inst->buf);
        sap_clearMsgQueue(inst);
        sap_resetInstance(inst);
    }
}

static inline void sap_handleDisconnect(struct sap_event *ev, struct sap *inst)
{
    void *event;
    const char *reason;

    sap_terminateCall(inst, 3, key_error, READ_ERROR_NONE);
    if (inst->pending[4] != 0) {
        sap_trace(3, inst->module, msg_disconnect_send);
        sap_terminateCall(inst, 4, key_error, WRITE_ERROR_NONE);
    }
    if (ev->type != 3) {
        sap_trace(3, inst->module, msg_disconnect_context);
    } else if (inst->pending[2] != 0) {
        sap_terminateCall(inst, 2, key_result, BSS_SAP_OK);
    } else if (inst->pending[1] != 0) {
        sap_terminateCall(inst, 1, key_result, BSS_SAP_ERROR_DEFAULT);
    } else {
        event = 0;
        switch ((unsigned int)ev->u.arg) {
        case 19:
            reason = REASON_REMOTE_TERMINATION;
            break;
        case 8:
            reason = REASON_LINK_LOSS;
            break;
        case 22:
            reason = REASON_LOCAL_TERMINATION;
            break;
        default:
            reason = REASON_OTHER;
            break;
        }
        if (GCFStruct_CreateEvnt(inst->buf, BSS_SAP_DISCONNECTED, &event) != 0) {
            sap_trace(3, inst->module, msg_disconnect_create);
        } else {
            if (GCFStruct_AppendIntFV(event, key_handle, inst->id) != 0)
                sap_trace(3, inst->module, msg_disconnect_append);
            if (sap_sendGCFResp(inst->module, event, key_reason, reason) != 0)
                sap_trace(3, inst->module, msg_disconnect_send);
        }
        event = 0;
    }
    if (_io_close(inst->io) != 0)
        sap_trace(3, inst->module, msg_disconnect_close);
    internStarRec_PAL_free(inst->buf);
    sap_clearMsgQueue(inst);
    sap_resetInstance(inst);
}

static inline int sap_prepareStoreData(struct sap *inst, struct sap_qmsg *msg, const void *data, int len)
{
    int fail = 0;

    msg->data = internStarRec_PAL_calloc(len, 1);
    if (msg->data == 0) {
        sap_trace(3, inst->module, msg_store_calloc);
        fail = 1;
    } else {
        StarRec_PAL_memcpy(msg->data, data, len);
        msg->len = len;
    }
    return fail;
}

static inline void sap_handleBtRx(struct sap_event *ev, struct sap *inst)
{
    struct sap_module *m = inst->module;
    int status[3];
    int resume = 1;
    int tx = 0;
    int err = 0;
    const void *data = ev->u.data;
    int len = ev->len;
    struct sap_qmsg *msg;

    if (MsgQueue_GetStatus(inst->queue, status) != 0) {
        sap_trace(3, m, msg_rx_status);
    } else if (status[0] < status[2]) {
        if (status[0] + 2 >= status[2]) resume = 0;
        if (status[0] == 0)
            tx = 1;
        msg = internStarRec_PAL_calloc(1, sizeof *msg);
        if (msg == 0) {
            sap_trace(3, m, msg_rx_calloc);
        } else if ((err = sap_prepareStoreData(inst, msg, data, len), err) != 0) {
            sap_trace(3, m, msg_rx_store);
            internStarRec_PAL_free(msg);
        } else if (MsgQueue_SendMsg(inst->queue, msg, 0) != 0) {
            sap_trace(3, m, msg_rx_send);
            internStarRec_PAL_free(msg->data);
            msg->data = 0;
            msg->len = 0;
            internStarRec_PAL_free(msg);
        }
    } else {
        sap_trace(3, m, msg_rx_full);
    }
    if (inst->pending[3] != 0 && tx == 1)
        sap_handleAppTx(inst);
    inst->f60 = resume;
}

int SAP_callback(struct sap_event *ev, struct sap *inst)
{
    int ret = 1;
    struct sap_module *m;

    if (inst == 0) {
        sap_trace(3, 0, msg_invalid_handle);
    } else if (inst->state == 0) {
        sap_trace(3, 0, msg_not_opened);
    } else {
        m = inst->module;
        switch (ev->type) {
        case 1:
            sap_trace(1, m, msg_connected);
            sap_handleConnect(ev, inst);
            inst->f12 = 1;
            inst->f60 = 1;
            break;
        case 2:
            sap_trace(1, m, msg_connect_error);
            if (inst->f12 == 0)
                sap_handleConnectError(ev, inst);
            else
                sap_trace(3, m, msg_connect_error_connected);
            inst->f12 = 0;
            break;
        case 3:
            sap_trace(1, m, msg_disconnected);
            sap_handleDisconnect(ev, inst);
            inst->f12 = 0;
            break;
        case 4:
            sap_trace(1, m, msg_data_sent);
            sap_terminateCall(inst, 4, key_error, WRITE_ERROR_NONE);
            break;
        case 5:
            sap_trace(1, m, msg_data_send_error);
            sap_terminateCall(inst, 4, key_error, WRITE_ERROR_DEFAULT);
            break;
        case 6:
            sap_trace(1, m, msg_data_received);
            sap_handleBtRx(ev, inst);
            break;
        case 7:
            sap_trace(1, m, msg_xoff);
            break;
        case 0:
            sap_trace(3, m, msg_invalid);
            break;
        default:
            sap_trace(3, m, msg_unknown);
            break;
        }
        ret = inst->f60;
    }
    return ret;
}
