/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_resp_header_failed[] __asm__("s_083840ec");
extern const char msg_parse_handle[] __asm__("s_08384124");
extern const char msg_parse_codec[] __asm__("s_08384160");
extern const char msg_not_used[] __asm__("s_0838418c");
extern const char msg_not_opened[] __asm__("s_083841c8");
extern const char msg_no_slc[] __asm__("s_083841fc");
extern const char msg_multiple_call[] __asm__("s_0838422c");
extern const char msg_append_data[] __asm__("s_0838424c");
extern const char key_data[] __asm__("s_08383d18");
extern const char str_empty[] __asm__("s_083840e8");
extern const char key_error[] __asm__("s_08383c24");
extern const char READ_ERROR_DEFAULT[] __asm__("s_08383c2c");

int SAP_callReadCb(struct sap_module *m, struct gcf_header *req) __asm__("FUN_081d2fd0");

int SAP_callReadCb(struct sap_module *m, struct gcf_header *req)
{
    int ret = 0;
    int sent = 0;
    void *resp = 0;
    int handle = 0;
    const char *codec = 0;
    struct sap *inst;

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
    } else {
        inst = &m->instances[handle - 1];
        if (inst->state == 0) {
            sap_trace(3, m, msg_not_used);
        } else if (inst->io == 0) {
            sap_trace(3, m, msg_not_opened);
        } else if (inst->f12 == 0) {
            sap_trace(3, m, msg_no_slc);
        } else if (inst->pending[3] != 0 || inst->pending[1] != 0 || inst->pending[2] != 0) {
            sap_trace(3, m, msg_multiple_call);
        } else {
            inst->rcodec = codec;
            inst->pending[3] = resp;
            ret = sap_handleAppTx(inst);
            if (ret == 0)
                sent = 1;
            resp = 0;
        }
    }
    if (resp != 0 && !sent) {
        if (GCFStruct_AppendStringFV(resp, key_data, str_empty) != 0)
            sap_trace(3, m, msg_append_data);
        ret = sap_sendGCFResp(m, resp, key_error, READ_ERROR_DEFAULT);
        resp = 0;
    }
    bss_unlock();
    return ret;
}
