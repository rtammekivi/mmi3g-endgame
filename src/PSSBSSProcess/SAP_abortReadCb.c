/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-skip-blocks */
#include "sap.h"

extern const char msg_no_pending[] __asm__("s_08384edc");
extern const char msg_append_data[] __asm__("s_08384f18");
extern const char key_data[] __asm__("s_08383d18");
extern const char str_empty[] __asm__("s_083840e8");
extern const char key_error[] __asm__("s_08383c24");
extern const char READ_ERROR_NONE[] __asm__("s_08383f80");

int SAP_abortReadCb(struct sap_module *m, struct gcf_header *req) __asm__("FUN_081d3be0");

int SAP_abortReadCb(struct sap_module *m, struct gcf_header *req)
{
    int ret = 0;
    struct sap *inst = 0;

    bss_lock();
    ret = 1;
    __asm__ volatile ("" : : "r" (ret));
    if (sap_checkParams(m, req) == 0 && sap_checkGcfHeaderContent(m, req, 3) == 0) {
        if (sap_findPendingCall(m, req, 3, &inst) != 0) {
            sap_trace(3, m, msg_no_pending);
        } else {
            if (GCFStruct_AppendStringFV(inst->pending[3], key_data, str_empty) != 0)
                sap_trace(3, m, msg_append_data);
            ret = sap_terminateCall(inst, 3, key_error, READ_ERROR_NONE);
            inst->pending[3] = 0;
        }
    }
    __asm__ volatile ("" : : "r" (ret));
    bss_unlock();
    return ret;
}
