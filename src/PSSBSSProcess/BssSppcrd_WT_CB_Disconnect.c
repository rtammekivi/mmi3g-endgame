/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-strict-aliasing */
struct BssSppcrdSlot {
    char pad[0x10];
    void *io;
    char pad14[0x128 - 0x14];
};

struct BssSppcrd {
    void *owner;
    int pad[5];
    struct BssSppcrdSlot *slots;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    int id;
    char pad08[0x60 - 0x08];
    void *discResp;
    void *discArg;
    void *discBuf;
};

struct BssSppcrdCtx {
    void *f00;
    struct BssSppcrdInst *inst;
};

struct BssSppcrdMsg {
    int type;
    void *buf;
    int pad[5];
};

extern const char s_error[] __asm__("s_08375904");
extern const char s_errorDefault[] __asm__("s_0837590c");
extern const char msg_send[] __asm__("s_083774bc");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssSppcrd_SendGCFResp(struct BssSppcrd *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssSppcrd_WT_CB_Disconnect(struct BssSppcrdCtx *ctx) __asm__("FUN_081c2ee0");

void BssSppcrd_WT_CB_Disconnect(struct BssSppcrdCtx *ctx)
{
    int fail = 0;
    struct BssSppcrdInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssSppcrd *self = inst->self;
        struct BssSppcrdMsg msg;
        struct BssSppcrdSlot *slots;
        void *io;
        int id;

        id = inst->id;
        msg.type = 1;
        msg.buf = inst->discBuf;
        slots = self->slots;
        io = slots[id - 1].io;
        if (io_write(io, &msg, 0) != 1) {
            if (BssSppcrd_SendGCFResp(self, inst->discResp, s_error, s_errorDefault) != 0) {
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
