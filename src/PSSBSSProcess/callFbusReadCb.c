/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char msg_resp_header_failed[] __asm__("s_0837c8a8");
extern const char key_codec[] __asm__("s_0837c6d4");
extern const char msg_parse_codec[] __asm__("s_0837c8dc");
extern const char msg_invalid_codec[] __asm__("s_0837c904");
extern const char msg_invalid_instance[] __asm__("s_0837c924");
extern const char msg_pending_read[] __asm__("s_0837c944");
extern const char key_data[] __asm__("s_0837bc18");
extern const char empty[] __asm__("s_0837bc18+8");
extern const char msg_append_failed[] __asm__("s_0837c974");
extern const char key_error[] __asm__("s_0837bb60");
extern const char BSS_FBUS_ERROR_DEFAULT[] __asm__("s_0837bb98");
extern const char msg_resp_failed[] __asm__("s_0837c9ac");

int callFbusReadCb(struct bssfbus *self, void *req) __asm__("FUN_081ca768");

int callFbusReadCb(struct bssfbus *self, void *req)
{
    int ret = 0;
    int *handle = 0;
    const char *codec = 0;
    void *resp = 0;
    struct bssfbus_inst *inst;

    bss_lock();
    if (fbus_CheckInstance(self, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        fbus_SendError(self, msg_resp_header_failed);
        ret = 1;
    } else if (fbus_checkGcfHeaderContent(req, self, &handle) != 0) {
    } else if (GCFStruct_GetIdentifier(req, key_codec, (void **)&codec) != 0) {
        fbus_SendError(self, msg_parse_codec);
    } else if (fbus_getCodec(codec) < 0) {
        fbus_SendError(self, msg_invalid_codec);
    } else {
        inst = &self->instances[*handle - 1];
        if (inst->used == 0) {
            fbus_SendError(self, msg_invalid_instance);
        } else if (inst->reading == 1) {
            fbus_SendError(self, msg_pending_read);
        } else {
            inst->codec = fbus_getCodec(codec);
            inst->reading = 1;
            inst->calls[6] = resp;
            ret = fbus_handleAppTx(inst);
            resp = 0;
        }
    }
    if (resp != 0) {
        if (GCFStruct_AppendStringFV(resp, key_data, empty) != 0)
            fbus_SendError(self, msg_append_failed);
        ret = 0;
        if (fbus_sendGCFResp(self, resp, key_error, BSS_FBUS_ERROR_DEFAULT) != 0) {
            fbus_SendError(self, msg_resp_failed);
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
