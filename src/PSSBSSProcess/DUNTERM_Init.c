/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_calloc_module[] __asm__("s_08382e8c");
extern const char msg_calloc_instances[] __asm__("s_08382ecc");
extern const char msg_codec_init[] __asm__("s_08382f0c");
extern const char msg_register_callbacks[] __asm__("s_08382f44");
extern struct dun_callback dunterm_callbacks[] __asm__("d_083b6480");

int DUNTERM_Init(struct dun_module **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081d12a4");

int DUNTERM_Init(struct dun_module **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct dun_module *m;
    unsigned i;

    StarRec_PAL_TimerInit(&dun_timer, 1000);
    if (out == 0 || owner == 0 || config == 0 || dispatcher == 0)
        return 1;
    m = internStarRec_PAL_calloc(1, sizeof *m);
    if (m == 0) {
        dun_SendError(owner, msg_calloc_module);
        ret = 1;
    } else {
        m->owner = owner;
        m->config = config;
        m->dispatcher = dispatcher;
        m->count = 1;
        m->instances = internStarRec_PAL_calloc(1, sizeof *m->instances);
        if (m->instances == 0) {
            dun_SendError(owner, msg_calloc_instances);
            internStarRec_PAL_free(m);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&m->codec, dun_ports) != 0) {
            dun_SendError(owner, msg_codec_init);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
            internStarRec_PAL_free(m);
            ret = 1;
        } else {
            for (i = 0; i < m->count; i++) {
                m->instances[i].name = 0;
                m->instances[i].gateway = 0;
                m->instances[i].io = 0;
                m->instances[i].id = i + 1;
                m->instances[i].owner = (void **)m;
                dun_Reset(&m->instances[i]);
            }
            if (ret != 0) {
                StarRec_StrCodecMgrDeInit(&m->codec);
                internStarRec_PAL_free(m->instances);
                m->instances = 0;
                internStarRec_PAL_free(m);
            } else if (dun_registerCallbacks(m, dunterm_callbacks) != 0) {
                CDispatcher_SendError2Router(owner, msg_register_callbacks);
                StarRec_StrCodecMgrDeInit(&m->codec);
                internStarRec_PAL_free(m->instances);
                m->instances = 0;
                internStarRec_PAL_free(m);
                ret = 1;
            } else {
                *out = m;
            }
        }
    }
    return ret;
}
