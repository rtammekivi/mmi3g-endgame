/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbftp {
    void *owner;
    int pad04[3];
    void *codec;
};

struct BssPbftpInst {
    struct BssPbftp *self;
    int id;
    int used;
    int connected;
    void *io;
    char *name;
    char pad18[0x78 - 0x18];
    void *pullResp;
    int pullArg;
    char *pullBuf;
    char pad84[0xa8 - 0x84];
    void *readResp;
    char padac[0xb4 - 0xac];
    char *readCodec;
    char padb8[0xc0 - 0xb8];
    int readPending;
    char rxBuf[0xa6c];
    unsigned long rxLen;
    int pending;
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
extern const char s_ok[] __asm__("s_08374494");
extern const char s_data[] __asm__("s_08373574");
extern const char d_08373157[] __asm__("d_08373157");
extern const char s_result[] __asm__("s_08374608");
extern const char s_readErrDefault[] __asm__("s_083735bc");
extern const char s_readLeak[] __asm__("s_0837475c");
extern const char s_readNone[] __asm__("s_08374774");
extern const char msg_appendString[] __asm__("s_08374628");
extern const char msg_readSend[] __asm__("s_08374668");
extern const char msg_encode[] __asm__("s_083746a0");
extern const char msg_calloc[] __asm__("s_083746dc");
extern const char msg_append[] __asm__("s_0837471c");
extern const char msg_send[] __asm__("s_08374784");
extern const char msg_resume[] __asm__("s_083747bc");
extern const char msg_pullSend[] __asm__("s_083747ec");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssPbftp_SendGCFResp(struct BssPbftp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bebfc");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen)
    __asm__("FUN_08049244");

void BssPbftp_WT_CB_Read(struct BssPbftpCtx *ctx) __asm__("FUN_081c0114");

void BssPbftp_WT_CB_Read(struct BssPbftpCtx *ctx)
{
    int fail = 0;
    struct BssPbftpInst *inst = 0;
    int len = 0;
    struct BssPbftp *self;
    struct BssPbftpMsg msg;
    char *buf;
    int rc;

    inst = ctx->inst;
    if (inst == 0)
        return;
    self = inst->self;
    if (inst->pullResp == 0) {
        if (inst->readResp != 0) {
            if (GCFStruct_AppendStringFV(inst->readResp, s_data, d_08373157 + 1) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_appendString);
                fail = 1;
            } else if (BssPbftp_SendGCFResp(self, inst->readResp, s_error, s_readErrDefault) != 0) {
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
                     ? BssPbftp_SendGCFResp(self, inst->readResp, s_error, s_readLeak)
                     : BssPbftp_SendGCFResp(self, inst->readResp, s_error, s_readNone)) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_send);
                    fail = 1;
                }
            }
            internStarRec_PAL_free(buf);
        }
        if (fail)
            GCFStruct_FreeGCFStruct(inst->readResp);
        inst->rxLen = 0;
        inst->readResp = 0;
        msg.type = 3;
        if (io_write(inst->io, &msg, 0) != 1)
            CDispatcher_SendError2Router(self->owner, msg_resume);
        if (inst->pending != 0 && inst->pullResp != 0) {
            if (BssPbftp_SendGCFResp(self, inst->pullResp, s_result, s_ok) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_pullSend);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->pullResp);
            inst->pullResp = 0;
            internStarRec_PAL_free(inst->pullBuf);
            inst->pullBuf = 0;
            inst->pullArg = 0;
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
