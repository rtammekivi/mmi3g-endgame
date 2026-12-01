/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbap {
    void *owner;
    int pad04[3];
    void *codec;
};

struct BssPbapPull {
    void *resp;
    int arg;
    char *buf;
    char pad0c[0x3c - 0x0c];
};

struct BssPbapInst {
    struct BssPbap *self;
    int id;
    int used;
    int connected;
    void *io;
    char pad14[0x144 - 0x14];
    void *readResp;
    char pad148[0x16c - 0x148];
    char *readCodec;
    char pad170[0x180 - 0x170];
    struct BssPbapPull pull[3];
    char pad234[0x2ac - 0x234];
    int readPending;
    char rxBuf[0xa6c];
    unsigned long rxLen;
    int pending;
};

struct BssPbapCtx {
    void *f00;
    struct BssPbapInst *inst;
};

struct BssPbapMsg {
    int type;
    void *buf;
    int pad[7];
};

extern const char s_error[] __asm__("s_08371440");
extern const char s_ok[] __asm__("s_0837233c");
extern const char s_data[] __asm__("s_083713f8");
extern const char d_08370dde[] __asm__("d_08370dde");
extern const char s_result[] __asm__("s_0837139c");
extern const char s_readErrDefault[] __asm__("s_08371448");
extern const char s_readLeak[] __asm__("s_083725ac");
extern const char s_readNone[] __asm__("s_083725c4");
extern const char msg_appendString[] __asm__("s_08372480");
extern const char msg_readSend[] __asm__("s_083724bc");
extern const char msg_encode[] __asm__("s_083724f0");
extern const char msg_calloc[] __asm__("s_0837252c");
extern const char msg_append[] __asm__("s_0837256c");
extern const char msg_send[] __asm__("s_083725d4");
extern const char msg_resume[] __asm__("s_0837260c");
extern const char msg_pullSend[] __asm__("s_0837263c");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssPbap_SendGCFResp(struct BssPbap *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bb844");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen)
    __asm__("FUN_08049244");

void BssPbap_WT_CB_Read(struct BssPbapCtx *ctx) __asm__("FUN_081bd390");

void BssPbap_WT_CB_Read(struct BssPbapCtx *ctx)
{
    int fail = 0;
    struct BssPbapInst *inst = 0;
    int len = 0;
    register struct BssPbap *self __asm__ ("r10");
    struct BssPbapMsg msg;
    register char *buf __asm__ ("r11");
    int rc;

    inst = ctx->inst;
    if (inst == 0)
        return;
    self = inst->self;
    if (inst->pull[0].resp == 0 && inst->pull[1].resp == 0 && inst->pull[2].resp == 0) {
        if (inst->readResp != 0) {
            if (GCFStruct_AppendStringFV(inst->readResp, s_data, d_08370dde + 2) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_appendString);
                fail = 1;
            } else if (BssPbap_SendGCFResp(self, inst->readResp, s_error, s_readErrDefault) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_readSend);
                fail = 1;
            }
        }
        if (fail)
            GCFStruct_FreeGCFStruct(inst->readResp);
        inst->readResp = 0;
        if (inst->readCodec != 0) {
            internStarRec_PAL_free(inst->readCodec);
            inst->readCodec = 0;
        }
        return;
    }
    if (inst->rxLen != 0) {
        if (StarRec_StrCodecMgrEncode(self->codec, inst->readCodec, inst->rxBuf, inst->rxLen, 0, &len) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_encode);
            fail = 1;
        } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
            CDispatcher_SendError2Router(self->owner, msg_calloc);
            fail = 1;
        } else if (StarRec_StrCodecMgrEncode(self->codec, inst->readCodec, inst->rxBuf, inst->rxLen, buf, &len) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_encode);
            internStarRec_PAL_free(buf);
            fail = 1;
        } else {
            if (GCFStruct_AppendStringFV(inst->readResp, s_data, buf) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_append);
                fail = 1;
            } else {
                if ((len - 1 != StarRec_PAL_strlen(buf)
                     ? BssPbap_SendGCFResp(self, inst->readResp, s_error, s_readLeak)
                     : BssPbap_SendGCFResp(self, inst->readResp, s_error, s_readNone)) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_send);
                    fail = 1;
                }
            }
            internStarRec_PAL_free(buf);
        }
        if (fail)
            GCFStruct_FreeGCFStruct(inst->readResp);
        inst->readResp = 0;
        inst->rxLen = 0;
        msg.type = 3;
        if (io_write(inst->io, &msg, 0) != 1)
            CDispatcher_SendError2Router(self->owner, msg_resume);
        if (inst->pending != 0) {
            struct BssPbapPull *p = 0;

            if (inst->pull[0].resp != 0)
                p = &inst->pull[0];
            else if (inst->pull[1].resp != 0)
                p = &inst->pull[1];
            else if (inst->pull[2].resp != 0)
                p = &inst->pull[2];
            if (p != 0) {
                if (({ int r_ = BssPbap_SendGCFResp(self, p->resp, s_result, s_ok);
                       __asm__ ("" : : "r" (buf)); r_; }) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_pullSend);
                    fail = 1;
                }
                if (fail)
                    GCFStruct_FreeGCFStruct(p->resp);
                p->resp = 0;
                internStarRec_PAL_free(p->buf);
                p->buf = 0;
                p->arg = 0;
            }
        }
        internStarRec_PAL_free(inst->readCodec);
        inst->readCodec = 0;
    } else
        inst->readPending = 1;
    if (fail) {
        GCFStruct_FreeGCFStruct(inst->readResp);
        inst->readResp = 0;
    }
}
