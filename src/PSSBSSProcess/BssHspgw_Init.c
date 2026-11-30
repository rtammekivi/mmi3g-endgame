/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

struct HspgwCall {
    const char *msg;
    const char *a;
    const char *b;
    void (*cb)(void);
};

struct HspgwAbrt {
    const char *msg;
    void (*cb)(void);
};

extern struct HspgwCall hspgw_calls[] __asm__("d_083b5be8");
extern struct HspgwAbrt hspgw_aborts[] __asm__("d_083b5ba0");
extern char hspgw_codecs[] __asm__("d_083b5b7c");

extern const char s_calloc_comp[] __asm__("s_0836ed44");
extern const char s_calloc_inst[] __asm__("s_0836ed7c");
extern const char s_codec_init[] __asm__("s_0836edb4");
extern const char s_queue_init[] __asm__("s_0836ede4");
extern const char s_register[] __asm__("s_0836ee0c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_StrCodecMgrInit(void **mgr, void *codecs) __asm__("FUN_08047c48");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b,
                                   void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx)
    __asm__("FUN_08048e54");

int BssHspgw_Init(struct BssHspgwInst **out, void *owner, void *cfg, void **dispatcher) __asm__("FUN_081b7ec4");

static int hspgw_registerCallbacks(struct BssHspgwInst *m)
{
    int i;
    unsigned char done = 0;

    for (i = 0; hspgw_calls[i].msg != 0 && !done; i++)
        if (CDispatcher_AddCallMsgListener((void *)m->f0, *(void **)m->f8, hspgw_calls[i].msg, hspgw_calls[i].a,
                                           hspgw_calls[i].b, hspgw_calls[i].cb, m) != 0)
            done = 1;
    for (i = 0; hspgw_aborts[i].msg != 0 && !done; i++)
        if (CDispatcher_AddAbrtMsgListener((void *)m->f0, *(void **)m->f8, hspgw_aborts[i].msg, hspgw_aborts[i].cb,
                                           m) != 0)
            done = 1;
    return !done;
}

int BssHspgw_Init(struct BssHspgwInst **out, void *owner, void *cfg, void **dispatcher)
{
    int ret = 0;
    struct BssHspgwInst *m;
    struct BssHspgwConn *c;
    int i;

    if (out == 0 || owner == 0 || cfg == 0 || dispatcher == 0)
        return 1;
    m = internStarRec_PAL_calloc(1, sizeof(struct BssHspgwInst));
    if (m == 0) {
        CDispatcher_SendError2Router(owner, s_calloc_comp);
        ret = 1;
    } else {
        m->count = 1;
        m->f0 = (int)owner;
        m->f4 = (int)cfg;
        m->f8 = (int)dispatcher;
        m->f14 = 16;
        m->conns = internStarRec_PAL_calloc(1, sizeof(struct BssHspgwConn));
        if (m->conns == 0) {
            CDispatcher_SendError2Router(owner, s_calloc_inst);
            internStarRec_PAL_free(m);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&m->codec, hspgw_codecs) != 0) {
            CDispatcher_SendError2Router(owner, s_codec_init);
            internStarRec_PAL_free(m->conns);
            m->conns = 0;
            internStarRec_PAL_free(m);
            ret = 1;
        } else {
            for (i = 0; i < m->count; i++) {
                m->conns[i].id = i + 1;
                m->conns[i].used = 0;
                m->conns[i].connected = 0;
                m->conns[i].module = m;
                m->conns[i].io = 0;
                m->conns[i].dest = 0;
                if (MsgQueue_Init(&m->conns[i].queue, m->f14) != 0) {
                    CDispatcher_SendError2Router(owner, s_queue_init);
                    ret = 1;
                }
            }
            if (ret != 0) {
                for (i = 0; i < m->count; i++)
                    if (m->conns[i].queue != 0)
                        MsgQueue_DeInit(&m->conns[i].queue);
                StarRec_StrCodecMgrDeInit(&m->codec);
                internStarRec_PAL_free(m->conns);
                m->conns = 0;
                internStarRec_PAL_free(m);
            } else if (hspgw_registerCallbacks(m) <= 0) {
                CDispatcher_SendError2Router(owner, s_register);
                for (i = 0; i < m->count; i++)
                    if (m->conns[i].queue != 0)
                        MsgQueue_DeInit(&m->conns[i].queue);
                StarRec_StrCodecMgrDeInit(&m->codec);
                internStarRec_PAL_free(m->conns);
                m->conns = 0;
                internStarRec_PAL_free(m);
                ret = 1;
            } else {
                *out = m;
            }
        }
    }
    return ret;
}
