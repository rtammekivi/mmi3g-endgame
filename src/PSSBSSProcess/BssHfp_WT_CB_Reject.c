/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHfpSlot {
    char pad[0x10];
    void *io;
    char pad14[0x118 - 0x14];
};

struct BssHfp {
    void *owner;
    int pad[5];
    struct BssHfpSlot *slots;
};

struct BssHfpInst {
    struct BssHfp *self;
    int id;
    void *used;
    void *f0c;
    void *io;
    char pad14[0x78 - 0x14];
    void *rejResp;
    void *rejArg;
    void *rejBuf;
};

struct BssHfpCtx {
    void *f00;
    struct BssHfpInst *inst;
};

struct BssHfpIoConfig {
    void (*callback)(void *);
    void *ctx;
};

struct BssHfpMsg {
    int type;
    void *arg;
    void *buf;
};

extern const char s_devPath[] __asm__("s_0836de0c");
extern const char s_result[] __asm__("s_0836ded8");
extern const char s_errorDefault[] __asm__("s_0836c8e0");
extern const char msg_send[] __asm__("s_0836dee0");

void *io_open(const char *path, void *config) __asm__("FUN_081d8018");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int io_close(void *io) __asm__("FUN_081d8098");
void BssHfp_Callback(void *ctx) __asm__("FUN_081b7210");
int BssHfp_SendGCFResp(struct BssHfp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b51b8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssHfp_WT_CB_Reject(struct BssHfpCtx *ctx) __asm__("FUN_081b6b14");

void BssHfp_WT_CB_Reject(struct BssHfpCtx *ctx)
{
    register void *zero __asm__ ("r10") = 0;
    struct BssHfpInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssHfp *self = inst->self;
        int id = inst->id;
        struct BssHfpMsg msg;
        struct BssHfpIoConfig cfg;

        cfg.callback = BssHfp_Callback;
        cfg.ctx = inst;
        inst->io = io_open(s_devPath, &cfg);
        if (inst->io == 0) {
            inst->used = zero;
            inst->f0c = zero;
            internStarRec_PAL_free(inst->rejBuf);
            inst->rejBuf = zero;
            inst->rejArg = zero;
            if (BssHfp_SendGCFResp(self, inst->rejResp, s_result, s_errorDefault) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_send);
                GCFStruct_FreeGCFStruct(inst->rejResp);
            }
            inst->rejResp = zero;
        } else {
            msg.type = 2;
            msg.buf = inst->rejBuf;
            msg.arg = inst->rejArg;
            if (io_write(self->slots[id - 1].io, &msg, 0) != 0) {
                internStarRec_PAL_free(inst->rejBuf);
                inst->rejBuf = 0;
                inst->rejArg = 0;
                io_close(inst->io);
                inst->io = 0;
                inst->used = 0;
                inst->f0c = 0;
                if (BssHfp_SendGCFResp(self, inst->rejResp, s_result, s_errorDefault) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_send);
                    GCFStruct_FreeGCFStruct(inst->rejResp);
                }
                inst->rejResp = 0;
            }
        }
    }
}
