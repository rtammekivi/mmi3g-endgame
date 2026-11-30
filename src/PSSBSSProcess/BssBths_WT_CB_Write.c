/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssBthsSlot {
    char pad[0x10];
    void *io;
    char pad14[0x128 - 0x14];
};

struct BssBths {
    void *owner;
    int pad[5];
    struct BssBthsSlot *slots;
};

struct BssBthsWrite {
    void *f00;
    void *resp;
    int len;
    char *buf;
};

struct BssBthsInst {
    struct BssBths *self;
    int id;
    char pad08[0xbc - 0x08];
    struct BssBthsWrite write;
};

struct BssBthsCtx {
    void *f00;
    struct BssBthsInst *inst;
};

struct BssBthsMsg {
    int type;
    int len;
    char *buf;
};

extern const char s_error[] __asm__("s_08375904");
extern const char s_writeErrorDefault[] __asm__("s_08375968");
extern const char msg_send[] __asm__("s_083783ec");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssBths_SendGCFResp(struct BssBths *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssBths_WT_CB_Write(struct BssBthsCtx *ctx) __asm__("FUN_081c4208");

void BssBths_WT_CB_Write(struct BssBthsCtx *ctx)
{
    int fail = 0;
    struct BssBthsInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssBths *self = inst->self;
        struct BssBthsMsg msg;
        struct BssBthsSlot *slots;
        void *io;
        int id;

        id = inst->id;
        msg.buf = inst->write.buf;
        msg.len = inst->write.len;
        slots = self->slots;
        msg.type = 0;
        io = slots[id - 1].io;
        if (msg.len != io_write(io, &msg, 0)) {
            if (BssBths_SendGCFResp(self, inst->write.resp, s_error, s_writeErrorDefault) != 0) {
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
