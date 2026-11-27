/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbftp {
    void *owner;
};

struct BssPbftpInst {
    struct BssPbftp *self;
    void *f04;
    void *f08;
    void *f0c;
    void *io;
    void *buf;
    char pad18[0x30 - 0x18];
    void *resp;
};

struct BssPbftpCtx {
    void *f00;
    struct BssPbftpInst *inst;
};

extern const char s_error[] __asm__("s_08373514");
extern const char s_none[] __asm__("s_08374494");
extern const char msg_send[] __asm__("s_083744dc");

int io_close(void *io) __asm__("FUN_081d8098");
void BssPbftp_RespondAllCalls(struct BssPbftpInst *inst, void *resp) __asm__("FUN_081bec80");
int BssPbftp_SendGCFResp(struct BssPbftp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bebfc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssPbftp_WT_CB_Close(struct BssPbftpCtx *ctx) __asm__("FUN_081bfd4c");

void BssPbftp_WT_CB_Close(struct BssPbftpCtx *ctx)
{
    int fail = 0;
    struct BssPbftpInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssPbftp *self = inst->self;

        if (io_close(inst->io) == 0) {
            BssPbftp_RespondAllCalls(inst, inst->resp);
            if (BssPbftp_SendGCFResp(self, inst->resp, s_error, s_none) != 0) {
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
