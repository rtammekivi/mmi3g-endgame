/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

extern const char BSS_OPPCLIENT_Read[] __asm__("s_0837a414");
extern const char BSS_OPPCLIENT_Write[] __asm__("s_0837a144");
extern const char key_error[] __asm__("s_0837a428");
extern const char READ_ERROR_DEFAULT[] __asm__("s_0837a430");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_0837a444");
extern const char key_result[] __asm__("s_0837a458");
extern const char BSS_OPPCLIENT_ERROR_DEFAULT[] __asm__("s_0837a460");

int OPPCLIENT_DeInit(struct oppclient_module **pm);

static inline void oppclient_freeInstance(struct oppclient *inst)
{
    unsigned i;
    struct gcf_header *resp;
    const char *ident;
    const char *value;

    if (inst == 0)
        return;
    for (i = 0; i < 4; i++) {
        if (inst->pending[i] != 0) {
            resp = inst->pending[i];
            ident = 0;
            value = 0;
            if (resp->src_addr != 0 && *resp->src_addr != 0) {
                if (StarRec_PAL_strcmp(*resp->src_addr, BSS_OPPCLIENT_Read) == 0) {
                    ident = key_error;
                    value = READ_ERROR_DEFAULT;
                } else if (StarRec_PAL_strcmp(*resp->src_addr, BSS_OPPCLIENT_Write) == 0) {
                    ident = key_error;
                    value = WRITE_ERROR_DEFAULT;
                } else {
                    ident = key_result;
                    value = BSS_OPPCLIENT_ERROR_DEFAULT;
                }
            }
            if (oppclient_sendGCFResp(inst->module, resp, ident, value) != 0)
                GCFStruct_FreeGCFStruct(resp);
            inst->pending[i] = 0;
        }
    }
    if (inst->io != 0) {
        _io_close(inst->io);
        inst->io = 0;
    }
    if (inst->queue != 0) {
        oppclient_clearMsgQueue(inst);
        MsgQueue_DeInit(&inst->queue);
    }
    inst->id = 0;
    inst->module = 0;
    inst->state = 0;
    inst->f12 = 0;
}

int OPPCLIENT_DeInit(struct oppclient_module **pm)
{
    int ret = 0;
    struct oppclient_module *m;
    int i;

    if (pm == 0)
        return 1;
    m = *pm;
    if (m == 0) {
        ret = 1;
    } else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++)
                oppclient_freeInstance(&m->instances[i]);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
        }
        StarRec_StrCodecMgrDeInit(&m->codec);
        internStarRec_PAL_free(m);
        m = 0;
        *pm = m;
    }
    return ret;
}
