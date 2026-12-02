/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char msg_resp_header_failed[] __asm__("s_0837c050");
extern const char BSS_FBUS_ERROR_DEFAULT[] __asm__("s_0837bb98");
extern const char key_data[] __asm__("s_0837bc18");
extern const char str_empty[] __asm__("s_0837bc20");
extern const char msg_append_data[] __asm__("s_0837c088");
extern const char key_error[] __asm__("s_0837bb60");
extern const char READ_ERROR_NONE[] __asm__("s_0837bc60");
extern const char BSS_FBUS_OK[] __asm__("s_0837c0c4");
extern const char key_result[] __asm__("s_0837bb90");

int callFbusReadAbortCb(struct bssfbus *self, void *req) __asm__("FUN_081c9c38");

int callFbusReadAbortCb(struct bssfbus *self, void *req)
{
    int ret = 0;
    const char *value = 0;
    int *handle = 0;
    void *resp = 0;
    struct bssfbus_inst *inst;
    void *call;

    bss_lock();
    if (fbus_CheckInstance(self, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        fbus_SendError(self, msg_resp_header_failed);
        ret = 1;
    } else if (fbus_checkGcfHeaderContent(req, self, &handle) != 0) {
        value = BSS_FBUS_ERROR_DEFAULT;
    } else {
        inst = &self->instances[*handle - 1];
        call = inst->calls[6];
        if (inst->reading == 1) {
            if (GCFStruct_AppendStringFV(call, key_data, str_empty) != 0) {
                fbus_SendError(self, msg_append_data);
                GCFStruct_FreeGCFStruct(call);
            }
            if (fbus_sendGCFResp(self, call, key_error, READ_ERROR_NONE) != 0) {
                GCFStruct_FreeGCFStruct(call);
                ret = 1;
            }
            inst->reading = 0;
            value = BSS_FBUS_OK;
        } else {
            value = BSS_FBUS_ERROR_DEFAULT;
        }
        call = 0;
        inst->calls[6] = 0;
    }
    if (resp != 0) {
        if (value == 0)
            value = BSS_FBUS_ERROR_DEFAULT;
        if (fbus_sendGCFResp(self, resp, key_result, value) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
