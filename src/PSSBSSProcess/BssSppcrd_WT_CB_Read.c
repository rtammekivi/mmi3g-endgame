/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct BssSppcrd {
    void *owner;
    int pad04[4];
    void *codec;
};

struct BssSppcrdMsg {
    char *data;
    int len;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    char pad04[0xd8 - 0x04];
    void *resp;
    char padDC[0xe4 - 0xdc];
    void *codecName;
    char padE8[0x120 - 0xe8];
    int empty;
    void *mq;
};

struct BssSppcrdCtx {
    void *f00;
    struct BssSppcrdInst *inst;
};

extern const char msg_status[] __asm__("s_083775bc");
extern const char msg_receive[] __asm__("s_083775f4");
extern const char msg_encode[] __asm__("s_0837762c");
extern const char msg_calloc[] __asm__("s_0837766c");
extern const char s_data[] __asm__("s_0837597c");
extern const char msg_append[] __asm__("s_083776ac");
extern const char s_error[] __asm__("s_08375904");
extern const char s_leak[] __asm__("s_083776ec");
extern const char s_none[] __asm__("s_08377704");
extern const char msg_send[] __asm__("s_08377714");
extern const char msg_invalid[] __asm__("s_08377750");

int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int StarRec_PAL_MsgQueueReceive(void *q, struct BssSppcrdMsg **msg) __asm__("FUN_08047adc");
int StarRec_StrCodecMgrEncode(void *mgr, void *codec, const void *data, int len, char *out, unsigned int *outLen)
    __asm__("FUN_08049244");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int BssSppcrd_SendGCFResp(struct BssSppcrd *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

void BssSppcrd_WT_CB_Read(struct BssSppcrdCtx *ctx) __asm__("FUN_081c3160");

void BssSppcrd_WT_CB_Read(struct BssSppcrdCtx *ctx)
{
    struct BssSppcrdInst *inst = 0;
    struct MsgQueueStatus st;
    struct BssSppcrdMsg *msg = 0;
    unsigned int len = 0;
    int fail = 0;
    struct BssSppcrd *self;
    register char *buf __asm__ ("r11");
    int rc;

    inst = ctx->inst;
    if (inst == 0)
        return;
    self = inst->self;
    if (MsgQueue_GetStatus(inst->mq, &st) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(self->owner, msg_status);
    } else if (st.count > 0) {
        if (StarRec_PAL_MsgQueueReceive(inst->mq, &msg) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_receive);
            fail = 1;
        } else if (msg != 0) {
            if (StarRec_StrCodecMgrEncode(self->codec, inst->codecName, msg->data, msg->len, 0, &len) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_encode);
                fail = 1;
            } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
                CDispatcher_SendError2Router(self->owner, msg_calloc);
                fail = 1;
            } else if (StarRec_StrCodecMgrEncode(self->codec, inst->codecName, msg->data, msg->len, buf, &len) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_encode);
                internStarRec_PAL_free(buf);
                fail = 1;
            } else {
                if (GCFStruct_AppendStringFV(inst->resp, s_data, buf) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_append);
                    fail = 1;
                } else {
                    if ((len - 1 != StarRec_PAL_strlen(buf)
                         ? BssSppcrd_SendGCFResp(self, inst->resp, s_error, s_leak)
                         : BssSppcrd_SendGCFResp(self, inst->resp, s_error, s_none)) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_send);
                        fail = 1;
                    }
                }
                internStarRec_PAL_free(buf);
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->resp);
            inst->resp = 0;
            internStarRec_PAL_free(msg->data);
            msg->data = 0;
            msg->len = 0;
            internStarRec_PAL_free(msg);
            msg = 0;
        } else {
            CDispatcher_SendError2Router(self->owner, msg_invalid);
            fail = 1;
        }
        internStarRec_PAL_free(inst->codecName);
        inst->codecName = 0;
    } else
        inst->empty = 1;
    if (fail) {
        GCFStruct_FreeGCFStruct(inst->resp);
        inst->resp = 0;
    }
}
