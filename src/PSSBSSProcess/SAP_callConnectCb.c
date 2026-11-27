/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char BSS_SAP_ERROR_DEFAULT[] __asm__("s_08383c5c");
extern const char BSS_SAP_ERROR_LINKKEY[] __asm__("s_083844bc");
extern const char BSS_SAP_ERROR_NO_FREE_INSTANCE[] __asm__("s_08384538");
extern const char key_result[] __asm__("s_08383c54");
extern const char key_handle[] __asm__("s_08383924");
extern const char key_address[] __asm__("s_08384460");
extern const char sap_device[] __asm__("s_08384640");
extern const char msg_resp_header_failed[] __asm__("s_08384424");
extern const char msg_parse_address[] __asm__("s_08384468");
extern const char msg_weak_linkkey[] __asm__("s_0838449c");
extern const char msg_reset_failed[] __asm__("s_083844d4");
extern const char msg_no_free_instance[] __asm__("s_08384504");
extern const char msg_null_src_addr[] __asm__("s_08384558");
extern const char msg_null_src_name[] __asm__("s_083845a4");
extern const char msg_calloc_failed[] __asm__("s_083845f8");
extern const char msg_open_failed[] __asm__("s_08384650");
extern const char msg_connect_failed[] __asm__("s_0838467c");
extern const char msg_close_failed[] __asm__("s_083846ac");
extern const char msg_append_handle[] __asm__("s_083846d8");

struct sap_io_config {
    int (*callback)(struct sap_event *ev, struct sap *inst);
    struct sap *ctx;
};

int SAP_callConnectCb(struct sap_module *m, struct gcf_header *req) __asm__("FUN_081d32ec");

static inline int sap_getFreeInstance(struct sap_module *m, struct sap **out)
{
    unsigned i;
    unsigned j;
    int id;

    *out = 0;
    for (i = 0; m->count > i + 1 && m->instances[i].state != 0; i++)
        ;
    if (m->instances[i].state == 0) {
        *out = &m->instances[i];
        id = (*out)->id;
        sap_resetInstance(*out);
        (*out)->state = 1;
        (*out)->f12 = 0;
        (*out)->data = 0;
        for (j = 0; j < 5; j++)
            (*out)->pending[j] = 0;
        if (MsgQueue_Reset((*out)->queue) != 0)
            sap_trace(3, m, msg_reset_failed);
    } else {
        *out = 0;
        id = 0;
    }
    return id;
}

static inline int sap_getGcfHeaderSrcAddrName(struct sap_module *m, struct gcf_header *message, char **out)
{
    int fail = 0;
    const char *name;
    int n;

    if (message->src_addr == 0) {
        sap_trace(3, m, msg_null_src_addr);
        fail = 1;
    } else if ((name = *message->src_addr) == 0) {
        sap_trace(3, m, msg_null_src_name);
        fail = 1;
    } else if (out != 0) {
        n = StarRec_PAL_strlen(name);
        *out = internStarRec_PAL_calloc(n + 1, 1);
        if (*out == 0) {
            sap_trace(3, m, msg_calloc_failed);
            fail = 1;
        } else {
            StarRec_PAL_strncpy(*out, name, n);
        }
    }
    return fail;
}

static inline void *sap_io_open(struct sap *inst)
{
    struct sap_io_config config;

    config.callback = SAP_callback;
    config.ctx = inst;
    return _io_open(sap_device, &config);
}

static inline int sap_io_connect(struct sap *inst, const char *addr)
{
    struct sap_msg msg;

    msg.type = 1;
    msg.data = (char *)addr;
    return _io_write(inst->io, &msg, 0) >= 0;
}

int SAP_callConnectCb(struct sap_module *m, struct gcf_header *req)
{
    int ret = 0;
    void *resp = 0;
    const char *addr = 0;
    const char *value = BSS_SAP_ERROR_DEFAULT;
    int sent = 0;
    struct sap *inst;

    bss_lock();
    if (sap_checkParams(m, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        sap_trace(3, m, msg_resp_header_failed);
        ret = 1;
    } else if (sap_checkGcfHeaderContent(m, req, 1) != 0) {
    } else if (GCFStruct_GetString(req, key_address, &addr) != 0) {
        sap_trace(3, m, msg_parse_address);
    } else if (BT_IsWeakLinkKey(addr, 0) == 1) {
        CDispatcher_SendInfo2Router(m->owner, msg_weak_linkkey);
        value = BSS_SAP_ERROR_LINKKEY;
    } else if (sap_getFreeInstance(m, &inst) == 0) {
        sap_trace(2, m, msg_no_free_instance);
        value = BSS_SAP_ERROR_NO_FREE_INSTANCE;
    } else if (sap_getGcfHeaderSrcAddrName(m, req, (char **)&inst->buf) != 0) {
        inst->state = 0;
    } else {
        inst->io = sap_io_open(inst);
        if (inst->io == 0) {
            sap_trace(3, m, msg_open_failed);
            inst->state = 0;
            internStarRec_PAL_free(inst->buf);
            inst->buf = 0;
        } else {
            inst->pending[1] = resp;
            if (!sap_io_connect(inst, addr)) {
                sap_trace(2, m, msg_connect_failed);
                if (_io_close(inst->io) != 0)
                    sap_trace(3, m, msg_close_failed);
                inst->io = 0;
                inst->state = 0;
                inst->pending[1] = 0;
                internStarRec_PAL_free(inst->buf);
                inst->buf = 0;
            } else {
                sent = 1;
            }
        }
    }
    if (resp != 0 && !sent) {
        if (GCFStruct_AppendIntFV(resp, key_handle, 0) != 0)
            sap_trace(3, m, msg_append_handle);
        ret = sap_sendGCFResp(m, resp, key_result, value);
        resp = 0;
    }
    bss_unlock();
    return ret;
}
