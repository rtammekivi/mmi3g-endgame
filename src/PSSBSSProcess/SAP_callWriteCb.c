/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_resp_header_failed[] __asm__("s_08383c74");
extern const char msg_parse_handle[] __asm__("s_08383cac");
extern const char msg_parse_codec[] __asm__("s_08383ce8");
extern const char key_data[] __asm__("s_08383d18");
extern const char msg_get_data[] __asm__("s_08383d20");
extern const char msg_not_used[] __asm__("s_08383d58");
extern const char msg_not_opened[] __asm__("s_08383d94");
extern const char msg_no_slc[] __asm__("s_08383dc8");
extern const char msg_write_busy[] __asm__("s_08383df8");
extern const char msg_multiple_call[] __asm__("s_08383e24");
extern const char msg_decode_failed[] __asm__("s_08383e48");
extern const char msg_calloc_failed[] __asm__("s_08383e80");
extern const char msg_io_data_failed[] __asm__("s_08383ebc");
extern const char msg_length_mismatch[] __asm__("s_08383ee8");
extern const char key_error[] __asm__("s_08383c24");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_08383c40");

int SAP_callWriteCb(struct sap_module *m, struct gcf_header *req) __asm__("FUN_081d2ad8");

int SAP_callWriteCb(struct sap_module *m, struct gcf_header *req)
{
    int ret = 0;
    void *resp = 0;
    int handle = 0;
    const char *codec = 0;
    const char *data = 0;
    int sent = 0;
    int len;
    char *buf;
    struct sap *inst;
    struct sap_msg msg;
    int n;

    bss_lock();
    if (sap_checkParams(m, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        sap_trace(3, m, msg_resp_header_failed);
        ret = 1;
    } else if (sap_checkGcfHeaderContent(m, req, 1) != 0) {
    } else if (sap_getGcfParamHandle(m, (int *)req, &handle) != 0) {
        sap_trace(3, m, msg_parse_handle);
    } else if (sap_getGcfParamCodec(m, req, &codec) != 0) {
        sap_trace(3, m, msg_parse_codec);
    } else if (GCFStruct_GetString(req, key_data, &data) != 0) {
        sap_trace(3, m, msg_get_data);
    } else {
        inst = &m->instances[handle - 1];
        if (inst->state == 0) {
            sap_trace(3, m, msg_not_used);
        } else if (inst->io == 0) {
            sap_trace(3, m, msg_not_opened);
        } else if (inst->f12 == 0) {
            sap_trace(3, m, msg_no_slc);
        } else if (inst->data != 0) {
            sap_trace(3, m, msg_write_busy);
        } else if (inst->pending[4] != 0 || inst->pending[1] != 0 || inst->pending[2] != 0) {
            sap_trace(3, m, msg_multiple_call);
        } else {
            len = 0;
            buf = 0;
            inst->wcodec = codec;
            if (StarRec_StrCodecMgrDecode(m->codec, codec, data, StarRec_PAL_strlen(data), buf, &len) != 0) {
                sap_trace(3, m, msg_decode_failed);
            } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
                sap_trace(3, m, msg_calloc_failed);
            } else if (StarRec_StrCodecMgrDecode(m->codec, codec, data, StarRec_PAL_strlen(data), buf, &len) != 0) {
                sap_trace(3, m, msg_decode_failed);
                internStarRec_PAL_free(buf);
            } else {
                inst->pending[4] = resp;
                msg.type = 0;
                msg.len = len;
                msg.data = buf;
                n = _io_write(inst->io, &msg, 0);
                if (n < 0) {
                    sap_trace(3, m, msg_io_data_failed);
                    internStarRec_PAL_free(buf);
                    buf = 0;
                    inst->pending[4] = 0;
                } else {
                    if (len != n)
                        sap_trace(2, m, msg_length_mismatch);
                    inst->data = buf;
                    sent = 1;
                }
            }
        }
    }
    if (resp != 0 && !sent) {
        ret = sap_sendGCFResp(m, resp, key_error, WRITE_ERROR_DEFAULT);
        resp = 0;
    }
    bss_unlock();
    return ret;
}
