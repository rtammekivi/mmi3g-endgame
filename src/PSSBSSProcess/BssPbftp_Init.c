/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbftpInst {
    struct BssPbftp *module;
    int id;
    char pad08[0xc0 - 0x08];
    int fc0;
    char padc4[0xb30 - 0xc4];
    int fb30;
    int fb34;
};

struct BssPbftp {
    void *owner;
    void *config;
    void **dispatcher;
    int count;
    void *codec;
    struct BssPbftpInst *instances;
};

struct BssPbftpCallback {
    int msg, a, b, c;
};

extern const char msg_calloc_component[] __asm__("s_08373358");
extern const char msg_calloc_instance[] __asm__("s_08373394");
extern const char msg_codec_init[] __asm__("s_083733cc");
extern const char msg_add_listener[] __asm__("s_083733fc");
extern const char msg_register_callbacks[] __asm__("s_0837343c");
extern const void *pbftp_codecs[] __asm__("d_083b5e00");
extern struct BssPbftpCallback pbftp_callbacks[] __asm__("d_083b5e24");

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_StrCodecMgrInit(void **mgr, const void **codecs) __asm__("FUN_08047c48");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, int msg, int a, int b, int c, void *ctx)
    __asm__("FUN_080481c0");

static inline int pbftp_registerCallbacks(struct BssPbftp *self)
{
    int fail = 0;
    struct BssPbftpCallback *p;
    int go;

    p = pbftp_callbacks;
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

int BssPbftp_Init(struct BssPbftp **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081bea44");

int BssPbftp_Init(struct BssPbftp **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct BssPbftp *m;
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
        } else if (StarRec_StrCodecMgrInit(&m->codec, pbftp_codecs) != 0) {
            CDispatcher_SendError2Router(owner, msg_codec_init);
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
            internStarRec_PAL_free(m);
            ret = 1;
        } else {
            for (i = 0; i < m->count; i++) {
                m->instances[i].id = i + 1;
                m->instances[i].fc0 = 0;
                m->instances[i].fb30 = 0;
                m->instances[i].fb34 = 0;
                m->instances[i].module = m;
            }
            if (ret != 0) {
                StarRec_StrCodecMgrDeInit(&m->codec);
                internStarRec_PAL_free(m->instances);
                m->instances = 0;
                internStarRec_PAL_free(m);
            } else if (pbftp_registerCallbacks(m) != 0) {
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
