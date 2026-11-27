/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char msg_calloc_component[] __asm__("s_08378ec4");
extern const char msg_calloc_instance[] __asm__("s_08378efc");
extern const char msg_codec_init[] __asm__("s_08378f34");
extern const char msg_queue_init[] __asm__("s_08378f64");
extern const char msg_add_listener[] __asm__("s_08378f88");
extern const char msg_register_callbacks[] __asm__("s_08378fc8");

struct bssopp_callback {
    int msg, a, b, c;
};

extern char opp_codecs[] __asm__("d_083b6028");
extern struct bssopp_callback opp_callbacks[] __asm__("d_083b604c");

int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");

static inline int opp_registerCallbacks(struct bssopp *self)
{
    int fail = 0;
    int i;

    for (i = 0; opp_callbacks[i].msg != 0 && !fail; i++) {
        if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, opp_callbacks[i].msg,
                                           opp_callbacks[i].a, opp_callbacks[i].b, opp_callbacks[i].c, self) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(self->owner, msg_add_listener);
        }
    }
    return !fail;
}

int OPP_Init(struct bssopp **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081c4de4");

int OPP_Init(struct bssopp **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct bssopp *m;
    unsigned i;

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
        } else if (StarRec_StrCodecMgrInit(&m->codec, opp_codecs) != 0) {
            CDispatcher_SendError2Router(owner, msg_codec_init);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
            internStarRec_PAL_free(m);
            ret = 1;
        } else {
            for (i = 0; i < m->count; i++) {
                m->instances[i].id = i + 1;
                m->instances[i].pending = 0;
                m->instances[i].module = m;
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
            } else if (opp_registerCallbacks(m) <= 0) {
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
