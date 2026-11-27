/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char BSS_SAP_OK[] __asm__("s_08384288");
extern const char BSS_SAP_ERROR_DEFAULT[] __asm__("s_08383c5c");
extern const char key_result[] __asm__("s_08383c54");
extern const char msg_resp_header_failed[] __asm__("s_08384294");
extern const char msg_parse_handle[] __asm__("s_083842d4");
extern const char msg_not_used[] __asm__("s_08384314");
extern const char msg_not_opened[] __asm__("s_08384354");
extern const char msg_no_slc[] __asm__("s_0838438c");
extern const char msg_multiple_call[] __asm__("s_083843c4");
extern const char msg_disconnect_failed[] __asm__("s_083843ec");

int SAP_callDisconnectCb(struct sap_module *m, struct gcf_header *req) __asm__("FUN_081d3178");

int SAP_callDisconnectCb(struct sap_module *m, struct gcf_header *req)
{
    int ret = 0;
    int sent = 0;
    const char *value = BSS_SAP_OK;
    void *resp = 0;
    int handle = 0;
    struct sap *inst;

    bss_lock();
    if (sap_checkParams(m, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        sap_trace(3, m, msg_resp_header_failed);
        ret = 1;
    } else if (sap_checkGcfHeaderContent(m, req, 1) != 0) {
        value = BSS_SAP_ERROR_DEFAULT;
    } else if (sap_getGcfParamHandle(m, (int *)req, &handle) != 0) {
        sap_trace(3, m, msg_parse_handle);
        value = BSS_SAP_ERROR_DEFAULT;
    } else {
        inst = &m->instances[handle - 1];
        if (inst->state == 0) {
            sap_trace(1, m, msg_not_used);
        } else if (inst->io == 0) {
            sap_trace(1, m, msg_not_opened);
        } else if (inst->f12 == 0) {
            sap_trace(1, m, msg_no_slc);
        } else if (inst->pending[2] != 0 || inst->pending[1] != 0) {
            sap_trace(3, m, msg_multiple_call);
            value = BSS_SAP_ERROR_DEFAULT;
        } else {
            inst->pending[2] = resp;
            if (sap_io_disconnect(inst) == 0) {
                sap_trace(2, m, msg_disconnect_failed);
                inst->pending[2] = 0;
            } else {
                sent = 1;
            }
        }
    }
    if (resp != 0 && !sent) {
        ret = sap_sendGCFResp(m, resp, key_result, value);
        resp = 0;
    }
    bss_unlock();
    return ret;
}
