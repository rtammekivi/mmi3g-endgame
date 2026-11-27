/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_calloc_component[] __asm__("s_08383a14");
extern const char msg_calloc_instance[] __asm__("s_08383a48");
extern const char msg_codec_init[] __asm__("s_08383a7c");
extern const char msg_queue_init[] __asm__("s_08383aac");
extern const char msg_add_call_listener[] __asm__("s_08383ad0");
extern const char msg_add_abort_listener[] __asm__("s_08383b14");
extern const char msg_register_callbacks[] __asm__("s_08383b58");
extern struct sap_callback sap_callbacks[] __asm__("d_083b65a0");
extern struct sap_abort_callback sap_abort_callbacks[] __asm__("d_083b6578");

int SAP_Init(struct sap_module **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081d2670");

static inline int sap_registerCallbacks(struct sap_module *self)
{
    int fail = 0;
    int i;

    for (i = 0; sap_callbacks[i].msg != 0 && !fail; i++) {
        if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, sap_callbacks[i].msg, sap_callbacks[i].a,
                                           sap_callbacks[i].b, sap_callbacks[i].c, self) != 0) {
            sap_trace(3, self, msg_add_call_listener);
            fail = 1;
        }
    }
    for (i = 0; sap_abort_callbacks[i].msg != 0 && !fail; i++) {
        if (CDispatcher_AddAbrtMsgListener(self->owner, *self->dispatcher, sap_abort_callbacks[i].msg,
                                           sap_abort_callbacks[i].a, self) != 0) {
            sap_trace(3, self, msg_add_abort_listener);
            fail = 1;
        }
    }
    return fail;
}

int SAP_Init(struct sap_module **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct sap_module *m;
    unsigned i;

    if (out == 0 || owner == 0 || config == 0 || dispatcher == 0)
        return 1;
    m = internStarRec_PAL_calloc(1, sizeof *m);
    if (m == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc_component);
        ret = 1;
    } else {
        m->owner = owner;
        m->config = config;
        m->dispatcher = dispatcher;
        m->count = 1;
        m->qsize = 16;
        m->instances = internStarRec_PAL_calloc(1, sizeof *m->instances);
        if (m->instances == 0) {
            CDispatcher_SendError2Router(owner, msg_calloc_instance);
            internStarRec_PAL_free(m);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&m->codec, sap_codecs) != 0) {
            CDispatcher_SendError2Router(owner, msg_codec_init);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
            internStarRec_PAL_free(m);
            ret = 1;
        } else {
            for (i = 0; i < m->count; i++) {
                m->instances[i].state = 0;
                m->instances[i].id = i + 1;
                m->instances[i].f12 = 0;
                m->instances[i].module = m;
                m->instances[i].io = 0;
                m->instances[i].buf = 0;
                if (MsgQueue_Init(&m->instances[i].queue, m->qsize) != 0) {
                    CDispatcher_SendError2Router(owner, msg_queue_init);
                    ret = 1;
                }
            }
            if (ret != 0) {
                for (i = 0; i < m->count; i++)
                    if (m->instances[i].queue != 0)
                        MsgQueue_DeInit(&m->instances[i].queue);
                StarRec_StrCodecMgrDeInit(&m->codec);
                internStarRec_PAL_free(m->instances);
                m->instances = 0;
                internStarRec_PAL_free(m);
            } else if (sap_registerCallbacks(m) != 0) {
                CDispatcher_SendError2Router(owner, msg_register_callbacks);
                for (i = 0; i < m->count; i++)
                    if (m->instances[i].queue != 0)
                        MsgQueue_DeInit(&m->instances[i].queue);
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
