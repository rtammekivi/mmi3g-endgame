/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GapConn {
    int used;
    void *a;
    void *b;
    void *c;
    void *d;
};

struct GapEntry {
    void *data;
    int pad[12];
};

struct LL {
    void *head;
    int pad[3];
};

struct BssGap {
    void *owner;
    void *cfg;
    void **dispatcher;
    char *devListFile;
    int pad10[3];
    int f1c;
    int f20;
    struct GapEntry *entries;
    int numEntries;
    int numConns;
    int active;
    struct GapConn *conns;
    int pad38;
    void *codec;
    int f40;
    char pad44[0x1e0 - 0x44];
    struct LL list;
    char pad1f0[0x6fc - 0x1f0];
};

struct GapCall {
    const char *msg;
    const char *a;
    const char *b;
    void (*cb)(void);
};

struct GapCb {
    const char *msg;
    void (*cb)(void);
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern int bssgap_running __asm__("d_083b574c");
extern struct GapCall bssgap_calls[] __asm__("d_083b5788");
extern struct GapCb bssgap_aborts[] __asm__("d_083b5778");
extern struct GapCb bssgap_resps[] __asm__("d_083b5768");
extern char bssgap_codecs[] __asm__("d_083b5750");

extern const char s_ll_init[] __asm__("s_0835cf78");
extern const char s_no_mem[] __asm__("s_0835cfbc");
extern const char s_DeviceListFilename[] __asm__("s_0835cffc");
extern const char s_bss_ddb[] __asm__("s_0835d010");
extern const char s_cfg_get[] __asm__("s_0835d018");
extern const char s_bss_init[] __asm__("s_0835d048");
extern const char s_register[] __asm__("s_0835d068");
extern const char s_codec_init[] __asm__("s_0835d090");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_LL_init(void *list) __asm__("FUN_0804801c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int ConfigMgr_GetValueStringDef(void *cfg, void *section, const char *key, const char *def, char **value, unsigned int *len) __asm__("FUN_08048000");
int BSS_Init(void *owner, void *cfg) __asm__("FUN_081a9140");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx) __asm__("FUN_08048e54");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int StarRec_StrCodecMgrInit(void **mgr, void *codecs) __asm__("FUN_08047c48");

int BssGap_Init(struct BssGap **out, void *owner, void *cfg, void **dispatcher) __asm__("FUN_081a95b8");

int BssGap_Init(struct BssGap **out, void *owner, void *cfg, void **dispatcher)
{
    int ret = 1;
    unsigned int len;
    int ok;
    struct GapCall *c;
    struct GapCb *b;

    if (out == 0 || owner == 0 || cfg == 0 || dispatcher == 0 || bssgap_running != 0)
        goto out;
    bssgap_running = 1;
    StarRec_PAL_memset(&bssgap, 0, sizeof bssgap);
    bssgap.f1c = 0;
    bssgap.f40 = 0;
    bssgap.f20 = 0;
    if (StarRec_LL_init(&bssgap.list) != 0) {
        bssgap.list.head = 0;
        CDispatcher_SendError2Router(owner, s_ll_init);
    }
    bssgap.owner = owner;
    bssgap.cfg = cfg;
    bssgap.dispatcher = dispatcher;
    bssgap.active = 0;
    bssgap.numConns = 16;
    bssgap.conns = internStarRec_PAL_calloc(16, sizeof(struct GapConn));
    if (bssgap.conns == 0) {
        bssgap.numConns = 0;
        CDispatcher_SendError2Router(owner, s_no_mem);
        goto out;
    }
    ok = 0;
    len = 0;
    if (ConfigMgr_GetValueStringDef(bssgap.cfg, *bssgap.dispatcher, s_DeviceListFilename, s_bss_ddb,
                                    &bssgap.devListFile, &len) == 0)
        ok = 1;
    if (!ok) {
        CDispatcher_SendError2Router(owner, s_cfg_get);
        goto out;
    }
    if (!BSS_Init(owner, cfg)) {
        CDispatcher_SendError2Router(owner, s_bss_init);
        goto out;
    }
    ok = 1;
    for (c = bssgap_calls; ok == 1 && c->msg != 0; c++)
        if (CDispatcher_AddCallMsgListener(bssgap.owner, *bssgap.dispatcher, c->msg, c->a, c->b, c->cb, &bssgap) != 0)
            ok = 0;
    for (b = bssgap_aborts; ok == 1 && b->msg != 0; b++)
        if (CDispatcher_AddAbrtMsgListener(bssgap.owner, *bssgap.dispatcher, b->msg, b->cb, &bssgap) != 0)
            ok = 0;
    for (b = bssgap_resps; ok == 1 && b->msg != 0; b++)
        if (CDispatcher_AddRespMsgListenerSrc(bssgap.owner, *bssgap.dispatcher, b->msg, b->cb, &bssgap) != 0)
            ok = 0;
    if (!ok) {
        CDispatcher_SendError2Router(owner, s_register);
        goto out;
    }
    if (StarRec_StrCodecMgrInit(&bssgap.codec, bssgap_codecs) != 0) {
        CDispatcher_SendError2Router(owner, s_codec_init);
        goto out;
    }
    *out = &bssgap;
    ret = 0;
out:
    return ret;
}
