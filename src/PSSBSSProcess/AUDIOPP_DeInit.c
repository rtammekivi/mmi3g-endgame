/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

extern const char AudioPP_SetMode[] __asm__("s_08385004");
extern const char AudioPP_GetParam[] __asm__("s_083850c8");
extern const char key_result[] __asm__("s_083853e8");
extern const char AUDIOPP_ERROR[] __asm__("s_083853f0");

int AUDIOPP_DeInit(struct audiopp_module **pm) __asm__("FUN_081d4124");

static inline void audiopp_freeInstance(struct audiopp *inst)
{
    unsigned i;
    struct gcf_header *resp;
    const char *ident;
    const char *value;

    if (inst == 0)
        return;
    for (i = 0; i < 3; i++) {
        if (inst->pending[i] != 0) {
            resp = inst->pending[i];
            ident = 0;
            value = 0;
            if (resp->src_addr != 0 && *resp->src_addr != 0) {
                if (StarRec_PAL_strcmp(*resp->src_addr, AudioPP_SetMode) == 0) {
                    ident = key_result;
                    value = AUDIOPP_ERROR;
                } else if (StarRec_PAL_strcmp(*resp->src_addr, AudioPP_GetParam) == 0) {
                    ident = key_result;
                    value = AUDIOPP_ERROR;
                } else {
                    ident = key_result;
                    value = AUDIOPP_ERROR;
                }
            }
            if (audiopp_sendGCFResp(inst->module, resp, ident, value) != 0)
                GCFStruct_FreeGCFStruct(resp);
            inst->pending[i] = 0;
        }
    }
    inst->id = 0;
    inst->module = 0;
    inst->state = 0;
    inst->f12 = 0;
}

int AUDIOPP_DeInit(struct audiopp_module **pm)
{
    int ret = 0;
    struct audiopp_module *m;
    int i;

    if (pm == 0)
        return 1;
    m = *pm;
    if (m == 0) {
        ret = 1;
    } else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++)
                audiopp_freeInstance(&m->instances[i]);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
        }
        if (m->codec != 0)
            StarRec_StrCodecMgrDeInit(&m->codec);
        internStarRec_PAL_free(m);
        m = 0;
        AudioPP_logic_Close();
        *pm = m;
    }
    return ret;
}
