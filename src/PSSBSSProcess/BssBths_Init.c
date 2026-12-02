/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssBthsInst {
    struct BssBths *module;
    int id;
    char pad08[0x120 - 0x08];
    int f120;
    void *queue;
};

struct BssBths {
    void *owner;
    void *config;
    void **dispatcher;
    int count;
    int queueSize;
    void *codec;
    struct BssBthsInst *instances;
};

struct BssBthsCallback {
    int msg, a, b, c;
};

extern const char msg_calloc_component[] __asm__("s_0837570c");
extern const char msg_calloc_instance[] __asm__("s_0837574c");
extern const char msg_codec_init[] __asm__("s_08375788");
extern const char msg_add_listener[] __asm__("s_083757e4");
extern const char msg_queue_init[] __asm__("s_083757bc");
extern const char msg_register_callbacks[] __asm__("s_08375824");
extern const void *bths_codecs[] __asm__("d_083b5ea4");
extern struct BssBthsCallback bths_callbacks[] __asm__("d_083b5ec8");

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_StrCodecMgrInit(void **mgr, const void **codecs) __asm__("FUN_08047c48");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, int msg, int a, int b, int c, void *ctx)
    __asm__("FUN_080481c0");

static inline int bths_registerCallbacks(struct BssBths *self)
{
    int fail = 0;
    struct BssBthsCallback *p;
    int go;

    p = bths_callbacks;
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

int BssBths_Init(struct BssBths **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081c0ab8");

int BssBths_Init(struct BssBths **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct BssBths *m;
    int i;

    if (out == 0 || owner == 0 || config == 0 || dispatcher == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_calloc(1, sizeof *m)) == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc_component);
        ret = 1;
    } else {
        m->owner = owner;
        m->config = config;
        m->dispatcher = dispatcher;
        m->count = 2;
        m->queueSize = 0x100;
        m->instances = internStarRec_PAL_calloc(2, sizeof *m->instances);
        if (m->instances == 0) {
            CDispatcher_SendError2Router(owner, msg_calloc_instance);
            internStarRec_PAL_free(m);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&m->codec, bths_codecs) != 0) {
            CDispatcher_SendError2Router(owner, msg_codec_init);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
            internStarRec_PAL_free(m);
            ret = 1;
        } else {
            for (i = 0; i < m->count; i++) {
                m->instances[i].id = i + 1;
                m->instances[i].f120 = 0;
                m->instances[i].module = m;
                if (MsgQueue_Init(&m->instances[i].queue, m->queueSize) != 0) {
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
            } else if (bths_registerCallbacks(m) != 0) {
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
