/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char msg_resp_header_failed[] __asm__("s_0837c6a0");
extern const char key_codec[] __asm__("s_0837c6d4");
extern const char msg_parse_codec[] __asm__("s_0837c6dc");
extern const char msg_invalid_codec[] __asm__("s_0837c708");
extern const char key_data[] __asm__("s_0837bc18");
extern const char msg_get_string[] __asm__("s_0837c728");
extern const char msg_invalid_instance[] __asm__("s_0837c75c");
extern const char msg_no_connection[] __asm__("s_0837c780");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_0837bb7c");
extern const char msg_write_busy[] __asm__("s_0837c7b0");
extern const char msg_decode[] __asm__("s_0837c7d8");
extern const char msg_calloc[] __asm__("s_0837c80c");
extern const char msg_write_failed[] __asm__("s_0837c844");
extern const char WRITE_ERROR_NONE[] __asm__("s_0837c868");
extern const char key_error[] __asm__("s_0837bb60");
extern const char msg_resp_failed[] __asm__("s_0837c87c");

int callFbusWriteCb(struct bssfbus *self, void *req) __asm__("FUN_081ca4ec");

int callFbusWriteCb(struct bssfbus *self, void *req)
{
    int ret = 0;
    int *handle = 0;
    const char *codec = 0;
    const char *data = 0;
    void *resp = 0;
    const char *value = 0;
    int len;
    char *buf;
    struct bssfbus_inst *inst;
    struct bssfbus_msg msg;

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
    } else if (GCFStruct_GetString(req, key_data, &data) != 0) {
        fbus_SendError(self, msg_get_string);
    } else {
        inst = &self->instances[*handle - 1];
        if (inst->used == 0) {
            fbus_SendError(self, msg_invalid_instance);
        } else if (inst->connected == 0) {
            fbus_SendError(self, msg_no_connection);
            value = WRITE_ERROR_DEFAULT;
        }
        if (inst->rxbuf != 0) {
            fbus_SendError(self, msg_write_busy);
        } else {
            len = 0;
            buf = 0;
            inst->codec = fbus_getCodec(codec);
            if (StarRec_StrCodecMgrDecode(self->codec, codec, data, StarRec_PAL_strlen(data), buf, &len) != 0) {
                fbus_SendError(self, msg_decode);
            } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
                fbus_SendError(self, msg_calloc);
            } else if (StarRec_StrCodecMgrDecode(self->codec, codec, data, StarRec_PAL_strlen(data), buf, &len) != 0) {
                fbus_SendError(self, msg_decode);
                internStarRec_PAL_free(buf);
            } else {
                msg.type = 0;
                msg.len = len;
                msg.addr = buf;
                if (_io_write(inst->io, &msg, 0) < 0) {
                    fbus_SendError(self, msg_write_failed);
                    internStarRec_PAL_free(buf);
                } else {
                    value = WRITE_ERROR_NONE;
                    inst->codec = fbus_getCodec(codec);
                    inst->rxbuf = buf;
                }
            }
        }
    }
    if (resp != 0) {
        if (value == 0)
            value = WRITE_ERROR_DEFAULT;
        if (fbus_sendGCFResp(self, resp, key_error, value) != 0) {
            fbus_SendError(self, msg_resp_failed);
            GCFStruct_FreeGCFStruct(resp);
            ret = 1;
        } else {
            ret = 0;
        }
    }
    resp = 0;
    bss_unlock();
    return ret;
}
