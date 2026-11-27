/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char BSS_SAP_Read[] __asm__("s_083834e8");
extern const char BSS_SAP_Write[] __asm__("s_083834f8");
extern const char key_error[] __asm__("s_08383c24");
extern const char READ_ERROR_DEFAULT[] __asm__("s_08383c2c");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_08383c40");
extern const char key_result[] __asm__("s_08383c54");
extern const char BSS_SAP_ERROR_DEFAULT[] __asm__("s_08383c5c");

int SAP_DeInit(struct sap_module **pm) __asm__("FUN_081d2970");

static inline void sap_freeInstance(struct sap *inst)
{
    unsigned i;
    struct gcf_header *resp;
    const char *ident;
    const char *value;

    if (inst == 0)
        return;
    for (i = 0; i < 5; i++) {
        if (inst->pending[i] != 0) {
            resp = inst->pending[i];
            ident = 0;
            value = 0;
            if (resp->src_addr != 0 && *resp->src_addr != 0) {
                if (StarRec_PAL_strcmp(*resp->src_addr, BSS_SAP_Read) == 0) {
                    ident = key_error;
                    value = READ_ERROR_DEFAULT;
                } else if (StarRec_PAL_strcmp(*resp->src_addr, BSS_SAP_Write) == 0) {
                    ident = key_error;
                    value = WRITE_ERROR_DEFAULT;
                } else {
                    ident = key_result;
                    value = BSS_SAP_ERROR_DEFAULT;
                }
            }
            if (sap_sendGCFResp(inst->module, resp, ident, value) != 0)
                GCFStruct_FreeGCFStruct(resp);
            inst->pending[i] = 0;
        }
    }
    if (inst->io != 0) {
        _io_close(inst->io);
        inst->io = 0;
    }
    if (inst->queue != 0) {
        sap_clearMsgQueue(inst);
        MsgQueue_DeInit(&inst->queue);
    }
    inst->id = 0;
    inst->module = 0;
    inst->state = 0;
    inst->f12 = 0;
}

int SAP_DeInit(struct sap_module **pm)
{
    int ret = 0;
    struct sap_module *m;
    unsigned i;

    if (pm == 0)
        return 1;
    m = *pm;
    if (m == 0) {
        ret = 1;
    } else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++)
                sap_freeInstance(&m->instances[i]);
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
