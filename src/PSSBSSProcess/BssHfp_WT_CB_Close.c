/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHfp {
    void *owner;
};

struct BssHfpInst {
    struct BssHfp *self;
    void *f04;
    void *f08;
    void *f0c;
    void *io;
    void *buf;
    char pad18[0x30 - 0x18];
    void *resp;
};

struct BssHfpCtx {
    void *f00;
    struct BssHfpInst *inst;
};

extern const char s_error[] __asm__("s_0836c7f8");
extern const char s_none[] __asm__("s_0836de90");
extern const char msg_send[] __asm__("s_0836df18");

int io_close(void *io) __asm__("FUN_081d8098");
void BssHfp_RespondAllCalls(struct BssHfpInst *inst, void *resp) __asm__("FUN_081b53e8");
int BssHfp_SendGCFResp(struct BssHfp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b51b8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssHfp_WT_CB_Close(struct BssHfpCtx *ctx) __asm__("FUN_081b6c30");

void BssHfp_WT_CB_Close(struct BssHfpCtx *ctx)
{
    int fail = 0;
    struct BssHfpInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssHfp *self = inst->self;

        if (io_close(inst->io) == 0) {
            BssHfp_RespondAllCalls(inst, inst->resp);
            if (BssHfp_SendGCFResp(self, inst->resp, s_error, s_none) != 0) {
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
