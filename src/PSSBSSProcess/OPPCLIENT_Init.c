/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

extern const char msg_calloc_component[] __asm__("s_0837a304");
extern const char msg_calloc_instance[] __asm__("s_0837a340");
extern const char msg_codec_init[] __asm__("s_0837a37c");
extern const char msg_queue_init[] __asm__("s_0837a3b0");
extern const char msg_register_callbacks[] __asm__("s_0837a3dc");
extern struct oppclient_codec oppclient_codecs[] __asm__("d_083b60bc");
extern struct oppclient_callback oppclient_callbacks[] __asm__("d_083b6108");
extern struct oppclient_abort_callback oppclient_abort_callbacks[] __asm__("d_083b60e0");

int OPPCLIENT_Init(struct oppclient_module **out, void *owner, void *config, void **dispatcher);

static inline int oppclient_registerCallbacks(struct oppclient_module *self)
{
    int fail = 0;
    int i;

    for (i = 0; oppclient_callbacks[i].msg != 0 && !fail; i++) {
        if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, oppclient_callbacks[i].msg,
                                           oppclient_callbacks[i].a, oppclient_callbacks[i].b,
                                           oppclient_callbacks[i].c, self) != 0)
            fail = 1;
    }
    for (i = 0; oppclient_abort_callbacks[i].msg != 0 && !fail; i++) {
        if (CDispatcher_AddAbrtMsgListener(self->owner, *self->dispatcher, oppclient_abort_callbacks[i].msg,
                                           oppclient_abort_callbacks[i].a, self) != 0)
            fail = 1;
    }
    return fail;
}

int OPPCLIENT_Init(struct oppclient_module **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct oppclient_module *m;
    int i;

    if (out == 0 || owner == 0 || config == 0 || dispatcher == 0)
        return 1;
    m = internStarRec_PAL_calloc(1, sizeof *m);
    if (m == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc_component);
        ret = 1;
    } else {
        m->count = 1;
        m->owner = owner;
        m->config = config;
        m->dispatcher = dispatcher;
        m->qsize = 16;
        m->instances = internStarRec_PAL_calloc(1, sizeof *m->instances);
        if (m->instances == 0) {
            CDispatcher_SendError2Router(owner, msg_calloc_instance);
            internStarRec_PAL_free(m);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&m->codec, oppclient_codecs) != 0) {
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
            } else if (oppclient_registerCallbacks(m) != 0) {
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
