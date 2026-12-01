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
    char pad08[0x60 - 0x08];
    void *discResp;
    void *discArg;
    void *discBuf;
};

struct BssHfpCtx {
    void *f00;
    struct BssHfpInst *inst;
};

struct BssHfpMsg {
    int type;
    void *arg;
    char *buf;
};

extern const char s_error[] __asm__("s_0836c7f8");
extern const char s_errorDefault[] __asm__("s_0836c8e0");
extern const char msg_send[] __asm__("s_0836df88");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssHfp_SendGCFResp(struct BssHfp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b51b8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssHfp_WT_CB_Disconnect(struct BssHfpCtx *ctx) __asm__("FUN_081b6d70");

void BssHfp_WT_CB_Disconnect(struct BssHfpCtx *ctx)
{
    int fail = 0;
    struct BssHfpInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssHfp *self = inst->self;
        struct BssHfpMsg msg;
        struct BssHfpSlot *slots;
        void *io;
        int id;

        id = inst->id;
        msg.type = 2;
        msg.buf = inst->discBuf;
        msg.arg = inst->discArg;
        slots = self->slots;
        io = slots[id - 1].io;
        if (io_write(io, &msg, 0) != 0) {
            if (BssHfp_SendGCFResp(self, inst->discResp, s_error, s_errorDefault) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(self->owner, msg_send);
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->discResp);
            inst->discResp = 0;
            internStarRec_PAL_free(inst->discBuf);
            inst->discBuf = 0;
            inst->discArg = 0;
        }
    }
}
