/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssSppcrdSlot {
    char pad[0x10];
    void *io;
    char pad14[0x128 - 0x14];
};

struct BssSppcrd {
    void *owner;
    int pad[5];
    void *slots;
};

struct BssSppcrdFeatures {
    void *f00;
    void *addr;
    void *features;
};

struct BssSppcrdFeat {
    char pad[0x34];
    void *resp;
    void *arg;
    struct BssSppcrdFeatures *buf;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    int id;
    char pad08[0xbc - 0x08];
    struct BssSppcrdFeat feat;
};

struct BssSppcrdCtx {
    void *f00;
    struct BssSppcrdInst *inst;
};

struct BssSppcrdMsg {
    int type;
    void *addr;
    void *features;
    int pad[4];
};

extern const char s_error[] __asm__("s_08375904");
extern const char s_errorDefault[] __asm__("s_0837590c");
extern const char s_errorNone[] __asm__("s_083773b0");
extern const char msg_send[] __asm__("s_08377780");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssSppcrd_SendGCFResp(struct BssSppcrd *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssSppcrd_WT_CB_RemoteFeaturesGet(struct BssSppcrdCtx *ctx) __asm__("FUN_081c3354");

void BssSppcrd_WT_CB_RemoteFeaturesGet(struct BssSppcrdCtx *ctx)
{
    int fail = 0;
    struct BssSppcrdInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssSppcrd *self;
        struct BssSppcrdFeat *feat = &inst->feat;
        struct BssSppcrdMsg msg;
        struct BssSppcrdSlot *slots;
        void *io;
        int id;
        int ret;
        int r;
        void *zero = 0;

        self = inst->self;
        id = inst->id;
        msg.addr = feat->buf->addr;
        msg.features = feat->buf->features;
        msg.type = 7;
        slots = (struct BssSppcrdSlot *)self->slots;
        io = slots[id - 1].io;
        ret = io_write(io, &msg, 0);
        internStarRec_PAL_free(feat->buf);
        feat->buf = zero;
        feat->arg = zero;
        if (ret < 0)
            r = BssSppcrd_SendGCFResp(self, feat->resp, s_error, s_errorDefault);
        else
            r = BssSppcrd_SendGCFResp(self, feat->resp, s_error, s_errorNone);
        if (r != 0) {
            fail = 1;
            CDispatcher_SendError2Router(self->owner, msg_send);
        }
        if (fail)
            GCFStruct_FreeGCFStruct(feat->resp);
        feat->resp = zero;
    }
}
