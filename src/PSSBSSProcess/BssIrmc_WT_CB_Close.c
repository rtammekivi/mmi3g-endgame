/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssIrmc {
    void *owner;
};

struct BssIrmcInst {
    struct BssIrmc *self;
    void *f04;
    void *f08;
    void *f0c;
    void *io;
    void *buf;
    char pad18[0x30 - 0x18];
    void *resp;
};

struct BssIrmcCtx {
    void *f00;
    struct BssIrmcInst *inst;
};

extern const char s_error[] __asm__("s_0836f3cc");
extern const char s_none[] __asm__("s_08370304");
extern const char msg_send[] __asm__("s_08370348");

int io_close(void *io) __asm__("FUN_081d8098");
void BssIrmc_RespondAllCalls(struct BssIrmcInst *inst, void *resp) __asm__("FUN_081b987c");
int BssIrmc_SendGCFResp(struct BssIrmc *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b97f8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssIrmc_WT_CB_Close(struct BssIrmcCtx *ctx) __asm__("FUN_081ba948");

void BssIrmc_WT_CB_Close(struct BssIrmcCtx *ctx)
{
    int fail = 0;
    struct BssIrmcInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssIrmc *self = inst->self;

        if (io_close(inst->io) == 0) {
            BssIrmc_RespondAllCalls(inst, inst->resp);
            if (BssIrmc_SendGCFResp(self, inst->resp, s_error, s_none) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(self->owner, msg_send);
            }
        }
        if (fail)
            GCFStruct_FreeGCFStruct(inst->resp);
        inst->io = 0;
        inst->resp = 0;
        internStarRec_PAL_free(inst->buf);
        inst->buf = 0;
        inst->f08 = 0;
        inst->f0c = 0;
    }
}
