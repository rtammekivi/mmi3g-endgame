/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

extern const char key_handle[] __asm__("s_0837a2fc");

int oppclient_terminateCall(struct oppclient *inst, unsigned slot, const char *ident, const char *value)
{
    struct gcf_header *call;
    int *handle;

    if (inst == 0)
        return 1;
    call = inst->pending[slot];
    if (call == 0)
        return 1;
    handle = 0;
    switch (slot) {
    case 0:
        if (GCFStruct_GetInteger((int *)call, key_handle, &handle) != 0)
            GCFStruct_AppendIntFV(call, key_handle, 0);
        break;
    case 3:
        internStarRec_PAL_free(inst->data);
        inst->data = 0;
        inst->wcodec = 0;
        break;
    }
    oppclient_sendGCFResp(inst->module, inst->pending[slot], ident, value);
    inst->pending[slot] = 0;
    switch (slot) {
    case 3:
        inst->data = 0;
        inst->wcodec = 0;
        break;
    }
    return 0;
}
