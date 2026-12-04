/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

extern const char key_handle[] __asm__("s_0837a2fc");
extern const char key_result[] __asm__("s_0837a458");
extern const char key_error[] __asm__("s_0837a428");
extern const char key_reason[] __asm__("s_0837a5b4");
extern const char BSS_OPPCLIENT_OK[] __asm__("s_0837a500");
extern const char BSS_OPPCLIENT_ERROR_DEFAULT[] __asm__("s_0837a460");
extern const char BSS_OPPCLIENT_ERROR_ABORTED[] __asm__("s_0837a5bc");
extern const char BSS_OPPCLIENT_DISCONNECTED[] __asm__("s_0837a598");
extern const char WRITE_ERROR_NONE[] __asm__("s_0837a514");
extern const char WRITE_ERROR_ABORTED[] __asm__("s_0837a5d8");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_0837a444");
extern const char REASON_REMOTE[] __asm__("s_0837a528");
extern const char REASON_LOCAL[] __asm__("s_0837a554");
extern const char REASON_OTHER[] __asm__("s_0837a57c");

static inline void oppclient_handleDisconnected(struct oppclient *inst, struct oppclient_event *ev)
{
    void *event;
    const char *reason;

    if (inst->pending[3] != 0)
        oppclient_terminateCall(inst, 3, key_error, WRITE_ERROR_NONE);
    if (inst->pending[2] != 0)
        oppclient_terminateCall(inst, 2, key_result, WRITE_ERROR_NONE);
    if (ev->type == 3) {
        if (inst->pending[1] != 0) {
            oppclient_terminateCall(inst, 1, key_result, BSS_OPPCLIENT_OK);
        } else if (inst->pending[0] != 0) {
            oppclient_terminateCall(inst, 0, key_result, BSS_OPPCLIENT_ERROR_DEFAULT);
        } else {
            event = 0;
            if (ev->reason == 1)
                reason = REASON_REMOTE;
            else if (ev->reason == 2)
                reason = REASON_LOCAL;
            else
                reason = REASON_OTHER;
            if (GCFStruct_CreateEvnt(inst->buf, BSS_OPPCLIENT_DISCONNECTED, &event) == 0) {
                GCFStruct_AppendIntFV(event, key_handle, inst->id);
                oppclient_sendGCFResp(inst->module, event, key_reason, reason);
            }
            event = 0;
        }
    }
    _io_close(inst->io);
    internStarRec_PAL_free(inst->buf);
    oppclient_clearMsgQueue(inst);
    oppclient_resetInstance(inst);
}

int OPPCLIENT_callback(struct oppclient_event *ev, struct oppclient *inst0)
{
    struct oppclient *inst;
    register int one __asm__("r0") = 1;
    inst = inst0;
    if (inst0 == 0)
        return one;
    if (inst->state == 0)
        return 1;
    switch (ev->type) {
    case 1:
        if (ev->type == 1 && inst->pending[0] != 0) {
            GCFStruct_AppendIntFV(inst->pending[0], key_handle, inst->id);
            oppclient_terminateCall(inst, 0, key_result, BSS_OPPCLIENT_OK);
        }
        inst->f12 = 1;
        inst->f60 = 1;
        break;
    case 2:
        if (inst->f12 == 0 && ev->type == 2 && inst->pending[0] != 0) {
            GCFStruct_AppendIntFV(inst->pending[0], key_handle, 0);
            oppclient_terminateCall(inst, 0, key_result, BSS_OPPCLIENT_ERROR_DEFAULT);
            _io_close(inst->io);
            internStarRec_PAL_free(inst->buf);
            oppclient_clearMsgQueue(inst);
            oppclient_resetInstance(inst);
        }
        inst->f12 = 0;
        break;
    case 3:
        oppclient_handleDisconnected(inst, ev);
        inst->f12 = 0;
        break;
    case 9:
        if (ev->type == 9 && inst->pending[2] != 0) {
            GCFStruct_AppendIntFV(inst->pending[2], key_handle, inst->id);
            oppclient_terminateCall(inst, 2, key_result, BSS_OPPCLIENT_OK);
        }
        break;
    case 10:
        if (inst->f48 == 1) {
            oppclient_terminateCall(inst, 2, key_result, BSS_OPPCLIENT_ERROR_ABORTED);
            inst->f48 = 0;
        } else {
            oppclient_terminateCall(inst, 2, key_result, BSS_OPPCLIENT_ERROR_DEFAULT);
        }
        break;
    case 4:
        oppclient_terminateCall(inst, 3, key_error, WRITE_ERROR_NONE);
        break;
    case 5:
        if (inst->f48 == 1)
            oppclient_terminateCall(inst, 3, key_error, WRITE_ERROR_ABORTED);
        else
            oppclient_terminateCall(inst, 3, key_error, WRITE_ERROR_DEFAULT);
        break;
    case 6:
    case 7:
    case 8:
        break;
    }
    return inst->f60;
}
