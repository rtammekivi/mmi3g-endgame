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

struct BssSppcrdWrite {
    void *f00;
    void *resp;
    int len;
    int buf;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    long id;
    char pad08[0xbc - 0x08];
    struct BssSppcrdWrite write;
};

struct BssSppcrdCtx {
    void *f00;
    struct BssSppcrdInst *inst;
};

struct BssSppcrdMsg {
    int type;
    void *buf;
    void *len;
    int pad[4];
};

extern const char s_error[] __asm__("s_08375904");
extern const char s_writeErrorDefault[] __asm__("s_08375968");
extern const char msg_send[] __asm__("s_08377580");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssSppcrd_SendGCFResp(struct BssSppcrd *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssSppcrd_WT_CB_Write(struct BssSppcrdCtx *ctx) __asm__("FUN_081c30b0");

void BssSppcrd_WT_CB_Write(struct BssSppcrdCtx *ctx)
{
    int fail = 0;
    struct BssSppcrdInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssSppcrd *self;
        struct BssSppcrdMsg msg;
        struct BssSppcrdSlot *slots;
        void *io;
        int id;

        self = inst->self;
        id = inst->id;
        msg.type = 4;
        msg.buf = (void *)inst->write.buf;
        msg.len = inst->write.len;
        io = ((struct BssSppcrdSlot *)self->slots)[id - 1].io;
        if (msg.len != io_write(io, &msg, 0)) {
            if (BssSppcrd_SendGCFResp(self, inst->write.resp, s_error, s_writeErrorDefault) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(self->owner, msg_send);
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->write.resp);
            inst->write.resp = 0;
            internStarRec_PAL_free(inst->write.buf);
            inst->write.buf = 0;
            inst->write.len = 0;
        }
    }
}
