/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

extern const char BSS_OPPCLIENT_ERROR_DEFAULT[] __asm__("s_0837a460");
extern const char BSS_OPPCLIENT_ERROR_NO_FREE_INSTANCE[] __asm__("s_0837a4c4");
extern const char key_result[] __asm__("s_0837a458");
extern const char key_handle[] __asm__("s_0837a2fc");
extern const char key_address[] __asm__("s_0837a4bc");
extern const char oppclient_device[] __asm__("s_0837a4ec");

struct oppclient_io_config {
    int (*callback)(struct oppclient_event *ev, struct oppclient *inst);
    int type;
    struct oppclient *ctx;
};

struct oppclient_connect_msg {
    int type;
    const char *addr;
    int pad[7];
};

static inline int oppclient_findFreeInstance(struct oppclient_module *m, struct oppclient **out)
{
    int i = 0;
    unsigned j;
    int id;

    if (m == 0)
        return 0;
    for (; m->count > i + 1 && m->instances[i].state != 0; i++)
        ;
    if (m->instances[i].state == 0) {
        *out = &m->instances[i];
        id = (*out)->id;
        oppclient_resetInstance(*out);
        (*out)->state = 1;
        (*out)->f12 = 0;
        (*out)->data = 0;
        for (j = 0; j < 4; j++)
            (*out)->pending[j] = 0;
        MsgQueue_Reset((*out)->queue);
    } else {
        *out = 0;
        id = 0;
    }
    return id;
}

static inline int oppclient_getFreeInstance(struct oppclient_module *m, struct oppclient **out)
{
    *out = 0;
    return oppclient_findFreeInstance(m, out);
}

static inline int oppclient_getGcfHeaderSrcAddrName(struct oppclient_module *m, struct gcf_header *message, char **out)
{
    int fail = 0;
    const char *name;
    int n;

    if (message->src_addr == 0) {
        fail = 1;
    } else if ((name = *message->src_addr) == 0) {
        fail = 1;
    } else if (out != 0) {
        n = StarRec_PAL_strlen(name);
        *out = internStarRec_PAL_calloc(n + 1, 1);
        if (*out == 0)
            fail = 1;
        else
            StarRec_PAL_strncpy(*out, name, n);
    }
    return fail;
}

static inline void *oppclient_io_open(struct oppclient *inst)
{
    struct oppclient_io_config config;

    config.callback = OPPCLIENT_callback;
    config.type = 3;
    config.ctx = inst;
    return _io_open(oppclient_device, &config);
}

static inline int oppclient_io_connect(struct oppclient *inst, const char *addr)
{
    struct oppclient_connect_msg msg;

    msg.type = 0;
    msg.addr = addr;
    return _io_write(inst->io, &msg, 0) >= 0;
}

int OPPCLIENT_callConnectCb(struct oppclient_module *m, struct gcf_header *req)
{
    int ret = 0;
    void *resp = 0;
    const char *addr = 0;
    struct oppclient *inst;
    const char *value = BSS_OPPCLIENT_ERROR_DEFAULT;
    int sent = 0;

    bss_lock();
    if (oppclient_CheckInstance(m, req) != 0 || oppclient_checkGcfHeaderContent(m, req, 1) != 0
        || GCFStruct_CreateRespHeader(req, &resp) != 0) {
        ret = 1;
    } else if (GCFStruct_GetString(req, key_address, &addr) != 0) {
    } else if (oppclient_getFreeInstance(m, &inst) == 0) {
        value = BSS_OPPCLIENT_ERROR_NO_FREE_INSTANCE;
    } else if (oppclient_getGcfHeaderSrcAddrName(m, req, (char **)&inst->buf) != 0) {
        inst->state = 0;
    } else {
        inst->io = oppclient_io_open(inst);
        if (*(void *volatile *)&inst->io == 0) {
            internStarRec_PAL_free(inst->buf);
            inst->buf = 0;
            oppclient_resetInstance(inst);
        } else {
            inst->pending[0] = resp;
            if (!oppclient_io_connect(inst, addr)) {
                _io_close(inst->io);
                internStarRec_PAL_free(inst->buf);
                inst->buf = 0;
                oppclient_resetInstance(inst);
            } else {
                sent = 1;
            }
        }
    }
    if (resp != 0 && !sent) {
        GCFStruct_AppendIntFV(resp, key_handle, 0);
        ret = oppclient_sendGCFResp(m, resp, key_result, value);
        resp = 0;
    }
    bss_unlock();
    return ret;
}
