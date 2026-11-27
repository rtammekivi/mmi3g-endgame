/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

extern const char key_result[] __asm__("s_0837a458");
extern const char BSS_OPPCLIENT_ERROR_DEFAULT[] __asm__("s_0837a460");

static inline int oppclient_io_close(struct oppclient *self)
{
    struct oppclient_msg msg;

    msg.type = 1;
    return _io_write(self->io, &msg, 0) >= 0;
}

int OPPCLIENT_callDisconnectCb(struct oppclient_module *m, struct gcf_header *req)
{
    int ret = 0;
    int sent = 0;
    void *resp = 0;
    int handle = 0;
    struct oppclient *inst;

    bss_lock();
    if (oppclient_CheckInstance(m, req) != 0) {
        ret = 1;
    } else if (oppclient_checkGcfHeaderContent(m, req, 1) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        ret = 1;
    } else if (oppclient_getGcfParamHandle(m, (int *)req, &handle) == 0) {
        inst = &m->instances[handle - 1];
        if (inst->state != 0 && inst->io != 0 && inst->f12 != 0 && inst->pending[1] == 0) {
            inst->pending[1] = resp;
            if (oppclient_io_close(inst) == 0)
                inst->pending[1] = 0;
            else
                sent = 1;
        }
    }
    if (resp != 0 && !sent) {
        ret = oppclient_sendGCFResp(m, resp, key_result, BSS_OPPCLIENT_ERROR_DEFAULT);
        resp = 0;
    }
    bss_unlock();
    return ret;
}
