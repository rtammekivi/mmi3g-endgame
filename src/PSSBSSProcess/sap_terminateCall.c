/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char key_handle[] __asm__("s_08383924");
extern const char key_data[] __asm__("s_08383d18");
extern const char str_empty[] __asm__("s_083840e8");
extern const char msg_append_handle[] __asm__("s_08384710");
extern const char msg_append_data[] __asm__("s_0838474c");
extern const char msg_send_failed[] __asm__("s_08384788");

int sap_terminateCall(struct sap *inst, unsigned slot, const char *ident, const char *value)
{
    struct gcf_header *call;
    int *handle;
    const char *data;

    if (inst == 0)
        return 1;
    call = inst->pending[slot];
    if (call == 0)
        return 1;
    handle = 0;
    data = 0;
    switch (slot) {
    case 1:
        if (GCFStruct_GetInteger((int *)call, key_handle, &handle) != 0)
            if (GCFStruct_AppendIntFV(call, key_handle, 0) != 0)
                sap_trace(3, inst->module, msg_append_handle);
        break;
    case 3:
        if (GCFStruct_GetString(call, key_data, &data) != 0)
            if (GCFStruct_AppendStringFV(call, key_data, str_empty) != 0)
                sap_trace(3, inst->module, msg_append_data);
        break;
    case 4:
        internStarRec_PAL_free(inst->data);
        inst->data = 0;
        inst->wcodec = 0;
        break;
    }
    if (sap_sendGCFResp(inst->module, inst->pending[slot], ident, value) != 0)
        sap_trace(3, inst->module, msg_send_failed);
    inst->pending[slot] = 0;
    switch (slot) {
    case 3:
        inst->rcodec = 0;
        break;
    case 4:
        inst->data = 0;
        inst->wcodec = 0;
        break;
    }
    return 0;
}
