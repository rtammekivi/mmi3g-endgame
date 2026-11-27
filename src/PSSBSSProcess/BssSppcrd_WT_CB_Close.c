/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssSppcrd {
    void *owner;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    void *f04;
    void *f08;
    void *f0c;
    void *io;
    void *buf;
    char pad18[0x30 - 0x18];
    void *resp;
};

struct BssSppcrdCtx {
    void *f00;
    struct BssSppcrdInst *inst;
};

extern const char s_error[] __asm__("s_08375904");
extern const char s_none[] __asm__("s_083773b0");
extern const char msg_send[] __asm__("s_08377440");

int io_close(void *io) __asm__("FUN_081d8098");
void BssSppcrd_RespondAllCalls(struct BssSppcrdInst *inst, void *resp) __asm__("FUN_081c0d60");
int BssSppcrd_SendGCFResp(struct BssSppcrd *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssSppcrd_WT_CB_Close(struct BssSppcrdCtx *ctx) __asm__("FUN_081c2da4");

void BssSppcrd_WT_CB_Close(struct BssSppcrdCtx *ctx)
{
    int fail = 0;
    struct BssSppcrdInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssSppcrd *self = inst->self;

        if (io_close(inst->io) == 0) {
            BssSppcrd_RespondAllCalls(inst, inst->resp);
            if (BssSppcrd_SendGCFResp(self, inst->resp, s_error, s_none) != 0) {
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
