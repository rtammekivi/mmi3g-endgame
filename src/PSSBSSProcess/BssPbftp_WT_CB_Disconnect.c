/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-strict-aliasing */
struct BssPbftpSlot {
    char pad[0x10];
    void *io;
    char pad14[0xb38 - 0x14];
};

struct BssPbftp {
    void *owner;
    int pad[4];
    struct BssPbftpSlot *slots;
};

struct BssPbftpInst {
    struct BssPbftp *self;
    int id;
    char pad08[0x60 - 0x08];
    void *discResp;
    void *discArg;
    void *discBuf;
};

struct BssPbftpCtx {
    void *f00;
    struct BssPbftpInst *inst;
};

struct BssPbftpMsg {
    int type;
    void *buf;
    int pad[7];
};

extern const char s_error[] __asm__("s_08373514");
extern const char s_errorDefault[] __asm__("s_0837351c");
extern const char msg_send[] __asm__("s_08374554");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssPbftp_SendGCFResp(struct BssPbftp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bebfc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssPbftp_WT_CB_Disconnect(struct BssPbftpCtx *ctx) __asm__("FUN_081bfe88");

void BssPbftp_WT_CB_Disconnect(struct BssPbftpCtx *ctx)
{
    int fail = 0;
    struct BssPbftpInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssPbftp *self = inst->self;
        struct BssPbftpMsg msg;
        struct BssPbftpSlot *slots;
        void *io;
        int id;

        id = inst->id;
        msg.type = 1;
        msg.buf = inst->discBuf;
        slots = self->slots;
        io = slots[id - 1].io;
        if (io_write(io, &msg, 0) != 1) {
            if (BssPbftp_SendGCFResp(self, inst->discResp, s_error, s_errorDefault) != 0) {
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
