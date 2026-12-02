/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbapInst {
    struct BssPbap *module;
    int id;
    char pad08[0x2ac - 0x08];
    int f2ac;
    char pad2b0[0xd1c - 0x2b0];
    int fd1c;
    int fd20;
};

struct BssPbap {
    void *owner;
    void *config;
    void **dispatcher;
    int count;
    void *codec;
    struct BssPbapInst *instances;
};

struct BssPbapCallback {
    int msg, a, b, c;
};

extern const char msg_calloc_component[] __asm__("s_0837128c");
extern const char msg_calloc_instance[] __asm__("s_083712c8");
extern const char msg_codec_init[] __asm__("s_08371300");
extern const char msg_add_listener[] __asm__("s_08371330");
extern const char msg_register_callbacks[] __asm__("s_08371370");
extern const void *pbap_codecs[] __asm__("d_083b5d1c");
extern struct BssPbapCallback pbap_callbacks[] __asm__("d_083b5d40");

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_StrCodecMgrInit(void **mgr, const void **codecs) __asm__("FUN_08047c48");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, int msg, int a, int b, int c, void *ctx)
    __asm__("FUN_080481c0");

static inline int pbap_registerCallbacks(struct BssPbap *self)
{
    int fail = 0;
    struct BssPbapCallback *p;
    int go;

    p = pbap_callbacks;
    go = (p->msg != 0) & !fail;
    for (;;) {
        if (!go)
            break;
        if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, p->msg, p->a, p->b, p->c, self) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_add_listener);
            fail = 1;
        }
        p++;
        go = (p->msg != 0) & !fail;
    }
    return fail;
}

int BssPbap_Init(struct BssPbap **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081bb68c");

int BssPbap_Init(struct BssPbap **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct BssPbap *m;
    int i;

    if (out == 0 || owner == 0 || config == 0 || dispatcher == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_calloc(1, sizeof *m)) == 0) {
        __asm__ volatile ("" : : "r" (ret), "r" (owner));
        CDispatcher_SendError2Router(owner, msg_calloc_component);
        ret = 1;
    } else {
        m->owner = owner;
        m->config = config;
        m->dispatcher = dispatcher;
        m->count = 1;
        m->instances = internStarRec_PAL_calloc(1, sizeof *m->instances);
        if (m->instances == 0) {
            CDispatcher_SendError2Router(owner, msg_calloc_instance);
            internStarRec_PAL_free(m);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&m->codec, pbap_codecs) != 0) {
            CDispatcher_SendError2Router(owner, msg_codec_init);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
            internStarRec_PAL_free(m);
            ret = 1;
        } else {
            for (i = 0; i < m->count; i++) {
                m->instances[i].id = i + 1;
                m->instances[i].f2ac = 0;
                m->instances[i].fd1c = 0;
                m->instances[i].fd20 = 0;
                m->instances[i].module = m;
            }
            if (ret != 0) {
                StarRec_StrCodecMgrDeInit(&m->codec);
                internStarRec_PAL_free(m->instances);
                m->instances = 0;
                internStarRec_PAL_free(m);
            } else if (pbap_registerCallbacks(m) != 0) {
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
