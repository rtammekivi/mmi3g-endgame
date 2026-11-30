/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHfp;

struct BssHfpInst {
    struct BssHfp *module;
    int id;
    char pad08[0x108 - 0x8];
    int f108;
    void *queue;
    char pad110[0x118 - 0x110];
};

struct BssHfp {
    void *owner;
    void *cfg;
    void **dispatcher;
    int count;
    int queueSize;
    void *codec;
    struct BssHfpInst *instances;
};

struct BssHfpCall {
    const char *msg;
    const char *a;
    const char *b;
    void (*cb)(void);
};

#define HFP_CALLS ((const struct BssHfpCall *)0x083b5acc)
extern char hfp_codecs[] __asm__("d_083b5aa8");

extern const char s_callocData[] __asm__("s_0836c514");
extern const char s_callocInst[] __asm__("s_0836c54c");
extern const char s_codecInit[] __asm__("s_0836c580");
extern const char s_queueInit[] __asm__("s_0836c5b0");
extern const char s_addListener[] __asm__("s_0836c5d4");
extern const char s_register[] __asm__("s_0836c614");
extern const char s_handsfree[] __asm__("s_0836c63c");
extern const char s_disableEcNr[] __asm__("s_0836c648");
extern const char s_getValue[] __asm__("s_0836c658");
extern const char s_disable3Way[] __asm__("s_0836c690");
extern const char s_disableCli[] __asm__("s_0836c6a8");
extern const char s_disableVr[] __asm__("s_0836c6b4");
extern const char s_disableRemVol[] __asm__("s_0836c6c0");

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_StrCodecMgrInit(void **mgr, void *codecs) __asm__("FUN_08047c48");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b,
                                   void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
unsigned short btlink_getMtu(void) __asm__("FUN_081d5398");
void btlink_setMtu() __asm__("FUN_081d53b0");

int BssHfp_Init(struct BssHfp **out, void *owner, void *cfg, void **dispatcher) __asm__("FUN_081b4e38");

static int hfp_registerCallbacks(struct BssHfp *m)
{
    const struct BssHfpCall *c = HFP_CALLS;
    int done = 0;

    while ((c->msg != 0) & !done) {
        if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, c->msg, c->a, c->b, c->cb, m) != 0) {
            CDispatcher_SendError2Router(m->owner, s_addListener);
            done = 1;
        }
        c++;
    }
    return done;
}

int BssHfp_Init(struct BssHfp **out, void *owner, void *cfg, void **dispatcher)
{
    int ret = 0;
    struct BssHfp *m;
    int i;
    int val;
    int mask;

    if (out == 0 || owner == 0 || cfg == 0 || dispatcher == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_calloc(1, sizeof(struct BssHfp))) == 0) {
        CDispatcher_SendError2Router(owner, s_callocData);
        ret = 1;
    } else {
        m->owner = owner;
        m->cfg = cfg;
        m->count = 2;
        m->dispatcher = dispatcher;
        m->queueSize = 0x100;
        m->instances = internStarRec_PAL_calloc(2, sizeof(struct BssHfpInst));
        if (m->instances == 0) {
            CDispatcher_SendError2Router(owner, s_callocInst);
            internStarRec_PAL_free(m);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&m->codec, hfp_codecs) != 0) {
            CDispatcher_SendError2Router(owner, s_codecInit);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
            internStarRec_PAL_free(m);
            ret = 1;
        } else {
            for (i = 0; i < m->count; i++) {
                m->instances[i].id = i + 1;
                m->instances[i].f108 = 0;
                m->instances[i].module = m;
                if (MsgQueue_Init(&m->instances[i].queue, m->queueSize) != 0) {
                    CDispatcher_SendError2Router(owner, s_queueInit);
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
            } else if (hfp_registerCallbacks(m) != 0) {
                CDispatcher_SendError2Router(owner, s_register);
                for (i = 0; i < m->count; i++)
                    if (m->instances[i].queue != 0)
                        MsgQueue_DeInit(&m->instances[i].queue);
                StarRec_StrCodecMgrDeInit(&m->codec);
                internStarRec_PAL_free(m->instances);
                m->instances = 0;
                internStarRec_PAL_free(m);
                ret = 1;
            } else {
                val = 0;
                mask = 0xffff;
                if (Config_GetInt(cfg, s_handsfree, s_disableEcNr, 0, 0, 1, 0, &val) != 0) {
                    CDispatcher_SendError2Router(owner, s_getValue);
                    ret = 1;
                } else
                    mask &= ~val;
                if (Config_GetInt(cfg, s_handsfree, s_disable3Way, 0, 0, 1, 0, &val) != 0) {
                    CDispatcher_SendError2Router(owner, s_getValue);
                    ret = 1;
                } else
                    mask &= ~(val << 1);
                if (Config_GetInt(cfg, s_handsfree, s_disableCli, 0, 0, 1, 0, &val) != 0) {
                    CDispatcher_SendError2Router(owner, s_getValue);
                    ret = 1;
                } else
                    mask &= ~(val << 2);
                if (Config_GetInt(cfg, s_handsfree, s_disableVr, 0, 0, 1, 0, &val) != 0) {
                    CDispatcher_SendError2Router(owner, s_getValue);
                    ret = 1;
                } else
                    mask &= ~(val << 3);
                if (Config_GetInt(cfg, s_handsfree, s_disableRemVol, 0, 0, 1, 0, &val) != 0) {
                    CDispatcher_SendError2Router(owner, s_getValue);
                    ret = 1;
                } else
                    mask &= ~(val << 4);
                btlink_setMtu(btlink_getMtu() & mask);
                *out = m;
            }
        }
    }
    return ret;
}
