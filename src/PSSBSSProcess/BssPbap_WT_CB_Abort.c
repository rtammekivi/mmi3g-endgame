/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbap {
    void *owner;
};

struct BssPbapCall {
    char pad00[0xc];
    void *resp;
    int len;
    void *buf;
    char pad18[0x3c - 0x18];
};

struct BssPbapPull {
    void *resp;
    int len;
    void *buf;
    char pad0c[0x3c - 0xc];
};

struct BssPbapInst {
    struct BssPbap *self;
    int pad04[3];
    void *io;
    char pad14[0xfc - 0x14];
    struct BssPbapCall abort;
    char pad138[0x180 - 0x138];
    struct BssPbapPull pull[3];
    char pad234[0xd1c - 0x234];
    int aborting;
    int pending;
};

struct BssPbapCtx {
    void *f00;
    struct BssPbapInst *inst;
};

struct BssPbapMsg {
    int type;
    int pad[8];
};

extern const char s_result[] __asm__("s_0837139c");
extern const char s_errorDefault[] __asm__("s_083713a4");
extern const char s_ok[] __asm__("s_0837233c");
extern const char msg_send[] __asm__("s_08372430");
extern const char s_aborted[] __asm__("s_08372468");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssPbap_SendGCFResp(struct BssPbap *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bb844");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssPbap_WT_CB_Abort(struct BssPbapCtx *ctx) __asm__("FUN_081bd238");

void BssPbap_WT_CB_Abort(struct BssPbapCtx *ctx)
{
    int fail = 0;
    int ret = 0;
    struct BssPbapInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssPbap *self = inst->self;

        if (inst->pending == 0) {
            struct BssPbapMsg msg;

            msg.type = 6;
            ret = io_write(inst->io, &msg, 0);
            if (ret != 1) {
                if (BssPbap_SendGCFResp(self, inst->abort.resp, s_result, s_errorDefault) != 0) {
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
            struct BssPbapPull *pull;

            inst->aborting = 0;
            if (BssPbap_SendGCFResp(self, inst->abort.resp, s_result, s_ok) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(self->owner, msg_send);
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->abort.resp);
            inst->abort.resp = 0;
            internStarRec_PAL_free(inst->abort.buf);
            inst->abort.buf = 0;
            inst->abort.len = 0;
            pull = 0;
            if (inst->pull[0].resp != 0)
                pull = &inst->pull[0];
            else if (inst->pull[1].resp != 0)
                pull = &inst->pull[1];
            else if (inst->pull[2].resp != 0)
                pull = &inst->pull[2];
            if (pull != 0) {
                if (BssPbap_SendGCFResp(self, pull->resp, s_result, s_aborted) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(self->owner, msg_send);
                }
                if (fail)
                    GCFStruct_FreeGCFStruct(pull->resp);
                pull->resp = 0;
                internStarRec_PAL_free(pull->buf);
                pull->buf = 0;
                pull->len = 0;
            }
        }
    }
}
