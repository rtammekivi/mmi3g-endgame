/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbftp {
    void *owner;
};

struct BssPbftpCall {
    void *resp;
    int len;
    void *buf;
};

struct BssPbftpInst {
    struct BssPbftp *self;
    int pad04[3];
    void *io;
    char pad14[0x78 - 0x14];
    struct BssPbftpCall pull;
    char pad84[0x90 - 0x84];
    struct BssPbftpCall abort;
    char pad9c[0xb30 - 0x9c];
    int aborting;
    int pending;
};

struct BssPbftpCtx {
    void *f00;
    struct BssPbftpInst *inst;
};

struct BssPbftpMsg {
    int type;
    int pad[8];
};

extern const char s_error[] __asm__("s_08373514");
extern const char s_errorDefault[] __asm__("s_0837351c");
extern const char s_ok[] __asm__("s_08374494");
extern const char msg_send[] __asm__("s_083745cc");
extern const char s_result[] __asm__("s_08374608");
extern const char s_aborted[] __asm__("s_08374610");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssPbftp_SendGCFResp(struct BssPbftp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bebfc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssPbftp_WT_CB_Abort(struct BssPbftpCtx *ctx) __asm__("FUN_081bffec");

void BssPbftp_WT_CB_Abort(struct BssPbftpCtx *ctx)
{
    int fail = 0;
    int ret = 0;
    struct BssPbftpInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssPbftp *self = inst->self;

        if (inst->pending == 0) {
            struct BssPbftpMsg msg;

            msg.type = 6;
            ret = io_write(inst->io, &msg, 0);
            if (ret != 1) {
                if (BssPbftp_SendGCFResp(self, inst->abort.resp, s_error, s_errorDefault) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(self->owner, msg_send);
                }
                if (fail)
                    GCFStruct_FreeGCFStruct(inst->abort.resp);
                inst->abort.resp = 0;
                internStarRec_PAL_free(inst->abort.buf);
                inst->abort.buf = 0;
                inst->abort.len = 0;
            }
        } else {
            inst->aborting = 0;
            if (BssPbftp_SendGCFResp(self, inst->abort.resp, s_error, s_ok) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(self->owner, msg_send);
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->abort.resp);
            inst->abort.resp = 0;
            internStarRec_PAL_free(inst->abort.buf);
            inst->abort.buf = 0;
            inst->abort.len = 0;
            if (inst->pull.resp != 0) {
                if (BssPbftp_SendGCFResp(self, inst->pull.resp, s_result, s_aborted) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(self->owner, msg_send);
                }
                if (fail)
                    GCFStruct_FreeGCFStruct(inst->pull.resp);
                inst->pull.resp = 0;
                internStarRec_PAL_free(inst->pull.buf);
                inst->pull.buf = 0;
                inst->pull.len = 0;
            }
        }
    }
}
