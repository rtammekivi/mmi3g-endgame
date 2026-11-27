/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fno-gcse */
#include "oppclient.h"

extern const char key_length[] __asm__("s_0837a47c");
extern const char key_type[] __asm__("s_0837a484");
extern const char key_name[] __asm__("s_0837a48c");
extern const char key_result[] __asm__("s_0837a458");
extern const char BSS_OPPCLIENT_ERROR_DEFAULT[] __asm__("s_0837a460");

static inline int oppclient_io_push(struct oppclient *self, int length, const char *type, const char *name)
{
    struct oppclient_msg msg;

    msg.type = 4;
    msg.length = length;
    msg.ftype = type;
    msg.name = name;
    return _io_write(self->io, &msg, 0);
}

int OPPCLIENT_callPushCb(struct oppclient_module *m, struct gcf_header *req)
{
    int ret = 0;
    int sent = 0;
    void *resp = 0;
    int handle = 0;
    int *length = 0;
    const char *name = 0;
    const char *type = 0;
    struct oppclient *inst;

    bss_lock();
    if (oppclient_CheckInstance(m, req) != 0) {
        ret = 1;
    } else if (oppclient_checkGcfHeaderContent(m, req, 1) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        ret = 1;
    } else {
        oppclient_getGcfParamHandle(m, (int *)req, &handle);
    }
    if (GCFStruct_GetInteger((int *)req, key_length, &length) != 0) {
        ret = 1;
    } else if (GCFStruct_GetString(req, key_type, &type) == 0 && GCFStruct_GetString(req, key_name, &name) == 0) {
        inst = &m->instances[handle - 1];
        if (inst->state != 0 && inst->io != 0 && inst->f12 != 0 && inst->data == 0 && inst->pending[2] == 0
            && inst->pending[3] == 0) {
            inst->pending[2] = resp;
            if (oppclient_io_push(inst, *length, type, name) < 0)
                inst->pending[2] = 0;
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
