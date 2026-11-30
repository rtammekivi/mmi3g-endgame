/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfHeader {
    char *name;
};

struct Gcf {
    int f00[4];
    struct GcfHeader *hdr;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    int id;
    int used;
    int f0c;
    void *io;
    char *name;
    struct Gcf *resp;
    char pad1c[0x128 - 0x1c];
};

struct BssSppcrd {
    void *owner;
    void *cfg;
    int pad[4];
    struct BssSppcrdInst *insts;
};

struct BssSppcrdCtx {
    void *f00;
    struct BssSppcrdInst *inst;
};

struct BssSppcrdIoConfig {
    void (*callback)(void *);
    void *ctx;
};

struct BssSppcrdScoParams {
    int enabled;
    int packetType;
    int txBandwidth;
    int rxBandwidth;
    int maxLatency;
    int retransmission;
};

struct BssSppcrdScoMsg {
    int type;
    union {
        struct BssSppcrdScoParams params;
        void *p;
    };
};
extern const char s_devPath[] __asm__("s_0837713c");
extern const char s_service[] __asm__("s_0837714c");
extern const char s_scoParams[] __asm__("s_0837715c");
extern const char msg_maxLat[] __asm__("s_08377170");
extern const char msg_packetType[] __asm__("s_083771b8");
extern const char msg_retransmission[] __asm__("s_08377204");
extern const char msg_rxBandwidth[] __asm__("s_08377258");
extern const char msg_txBandwidth[] __asm__("s_083772a8");
extern const char msg_readConfig[] __asm__("s_083772fc");
extern const char msg_calloc[] __asm__("s_08377334");
extern const char s_handle[] __asm__("s_08375dec");
extern const char msg_append[] __asm__("s_08377374");
extern const char s_error[] __asm__("s_08375904");
extern const char s_errorDefault[] __asm__("s_0837590c");
extern const char s_errorNone[] __asm__("s_083773b0");
extern const char msg_send[] __asm__("s_083773c8");

void *io_open(const char *path, void *config) __asm__("FUN_081d8018");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssSppcrd_Callback(void *ctx) __asm__("FUN_081c34bc");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssSppcrd_SendGCFResp(struct BssSppcrd *self, void *gcf, const char *ident, const char *value)
    __asm__("FUN_081c0cdc");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

void BssSppcrd_WT_CB_Open(struct BssSppcrdCtx *ctx) __asm__("FUN_081c29a4");

static int ReadConfiguration(struct BssSppcrd *self, struct BssSppcrdScoParams *p)
{
    int ok = 0;

    if (Config_GetInt(self->cfg, s_service, s_scoParams, 0, 0, 1, 0, &p->enabled) != 0)
        CDispatcher_SendError2Router(self->owner, msg_maxLat);
    if (Config_GetInt(self->cfg, s_service, s_scoParams, 1, 0, 0xff, 7, &p->maxLatency) != 0)
        CDispatcher_SendError2Router(self->owner, msg_maxLat);
    else if (Config_GetInt(self->cfg, s_service, s_scoParams, 2, 0, 0x1ff, 7, &p->packetType) != 0)
        CDispatcher_SendError2Router(self->owner, msg_packetType);
    else if (Config_GetInt(self->cfg, s_service, s_scoParams, 3, 0, 0xff, 1, &p->retransmission) != 0)
        CDispatcher_SendError2Router(self->owner, msg_retransmission);
    else if (Config_GetInt(self->cfg, s_service, s_scoParams, 4, 0, 0xffff, 0x1f40, &p->rxBandwidth) != 0)
        CDispatcher_SendError2Router(self->owner, msg_rxBandwidth);
    else if (Config_GetInt(self->cfg, s_service, s_scoParams, 5, 0, 0xffff, 0x1f40, &p->txBandwidth) != 0)
        CDispatcher_SendError2Router(self->owner, msg_txBandwidth);
    else
        ok = 1;
    return ok;
}

void BssSppcrd_WT_CB_Open(struct BssSppcrdCtx *ctx)
{
    int fail = 0;
    struct BssSppcrdInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssSppcrdScoMsg msg;
        struct BssSppcrdScoParams params;
        struct BssSppcrdIoConfig cfg;
        char *name;
        unsigned int len;
        struct BssSppcrd *self = inst->self;
        int id = inst->id;

        cfg.callback = BssSppcrd_Callback;
        cfg.ctx = inst;
        inst->io = io_open(s_devPath, &cfg);
        if (inst->io == 0) {
            inst->used = 0;
            if (GCFStruct_AppendIntFV(self->insts[id - 1].resp, s_handle, 0) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_append);
                fail = 1;
            } else if (BssSppcrd_SendGCFResp(self, self->insts[id - 1].resp, s_error, s_errorDefault) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_send);
                fail = 1;
            }
        } else {
            name = inst->resp->hdr->name;
            len = StarRec_PAL_strlen(name);

            if (ReadConfiguration(self, &params) == 0)
                CDispatcher_SendError2Router(self->owner, msg_readConfig);
            else {
                msg.type = 9;
                msg.params.enabled = params.enabled;
                msg.params.maxLatency = params.maxLatency;
                msg.params.packetType = params.packetType;
                msg.params.retransmission = params.retransmission;
                msg.params.rxBandwidth = params.rxBandwidth;
                msg.params.txBandwidth = params.txBandwidth;
                io_write(self->insts[id - 1].io, &msg, 0);
            }
            inst->name = internStarRec_PAL_calloc(len + 1, 1);
            if (inst->name == 0) {
                fail = 1;
                CDispatcher_SendError2Router(self->owner, msg_calloc);
            } else
                StarRec_PAL_strncpy(inst->name, name, len);
            if (GCFStruct_AppendIntFV(self->insts[id - 1].resp, s_handle, id) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_append);
                fail = 1;
            } else if (BssSppcrd_SendGCFResp(self, self->insts[id - 1].resp, s_error, s_errorNone) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_send);
                fail = 1;
            }
        }
        if (fail)
            GCFStruct_FreeGCFStruct(self->insts[id - 1].resp);
        self->insts[id - 1].resp = 0;
    }
}
