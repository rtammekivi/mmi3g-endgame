/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHfp {
    void *owner;
};

struct BssHfpCall {
    void *resp;
    void *arg;
    void *buf;
    char pad0c[0x18 - 0x0c];
};

struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct BssHfpMsg {
    void *data;
    int len;
};

struct BssHfpInst {
    struct BssHfp *self;
    char pad04[0x18 - 0x04];
    struct BssHfpCall open;
    struct BssHfpCall close;
    struct BssHfpCall connect;
    struct BssHfpCall disconnect;
    char pad78[0x90 - 0x78];
    void *connectResp;
    char pad94[0xa8 - 0x94];
    void *disconnectResp;
    char padAC[0xc0 - 0xac];
    struct BssHfpCall write;
    void *readResp;
    char padDC[0xe4 - 0xdc];
    void *readBuf;
    char padE8[0xf0 - 0xe8];
    struct BssHfpCall features;
    int pending;
    void *mq;
};

extern const char s_error[] __asm__("s_0836c7f8");
extern const char s_errorDefault[] __asm__("s_0836c8e0");
extern const char msg_send[] __asm__("s_0836c8f8");
extern const char s_writeErrorDefault[] __asm__("s_0836c894");
extern const char s_data[] __asm__("s_0836c7b4");
extern const char d_0836c0d5[] __asm__("d_0836c0d5");
extern const char msg_features[] __asm__("s_0836c988");
extern const char msg_append[] __asm__("s_0836c934");
extern const char s_readErrorDefault[] __asm__("s_0836c974");

int BssHfp_SendGCFResp(struct BssHfp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b51b8");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BssHfp_SendFeaturesResp(struct BssHfp *self, void *gcf, int version, int data, const char *value) __asm__("FUN_081b523c");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int StarRec_PAL_MsgQueueReceive(void *q, struct BssHfpMsg **msg) __asm__("FUN_08047adc");

void BssHfp_RespondAllCalls(struct BssHfpInst *inst, void *except) __asm__("FUN_081b53e8");

void BssHfp_RespondAllCalls(struct BssHfpInst *inst, void *except)
{
    struct MsgQueueStatus st;
    struct BssHfpMsg *msg;
    struct BssHfp *self = inst->self;

    if (inst->open.resp != 0 && except != inst->open.resp) {
        if (BssHfp_SendGCFResp(self, inst->open.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->open.resp);
        }
        inst->open.resp = 0;
        if (inst->open.buf != 0) {
            internStarRec_PAL_free(inst->open.buf);
            inst->open.buf = 0;
            inst->open.arg = 0;
        }
    }
    if (inst->close.resp != 0 && except != inst->close.resp) {
        if (BssHfp_SendGCFResp(self, inst->close.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->close.resp);
        }
        inst->close.resp = 0;
        if (inst->close.buf != 0) {
            internStarRec_PAL_free(inst->close.buf);
            inst->close.buf = 0;
            inst->close.arg = 0;
        }
    }
    if (inst->connect.resp != 0 && except != inst->connect.resp) {
        if (BssHfp_SendGCFResp(self, inst->connect.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->connect.resp);
        }
        inst->connect.resp = 0;
        if (inst->connect.buf != 0) {
            internStarRec_PAL_free(inst->connect.buf);
            inst->connect.buf = 0;
            inst->connect.arg = 0;
        }
    }
    if (inst->disconnect.resp != 0 && except != inst->disconnect.resp) {
        if (BssHfp_SendGCFResp(self, inst->disconnect.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->disconnect.resp);
        }
        inst->disconnect.resp = 0;
        if (inst->disconnect.buf != 0) {
            internStarRec_PAL_free(inst->disconnect.buf);
            inst->disconnect.buf = 0;
            inst->disconnect.arg = 0;
        }
    }
    if (inst->connectResp != 0 && except != inst->connectResp) {
        if (BssHfp_SendGCFResp(self, inst->connectResp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->connectResp);
        }
        inst->connectResp = 0;
    }
    if (inst->disconnectResp != 0 && except != inst->disconnectResp) {
        if (BssHfp_SendGCFResp(self, inst->disconnectResp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->disconnectResp);
        }
        inst->disconnectResp = 0;
    }
    if (inst->write.resp != 0 && except != inst->write.resp) {
        if (BssHfp_SendGCFResp(self, inst->write.resp, s_error, s_writeErrorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->write.resp);
        }
        inst->write.resp = 0;
        if (inst->write.buf != 0) {
            internStarRec_PAL_free(inst->write.buf);
            inst->write.buf = 0;
            inst->write.arg = 0;
        }
    }
    if (inst->readResp != 0 && except != inst->readResp) {
        if (GCFStruct_AppendStringFV(inst->readResp, s_data, d_0836c0d5 + 3) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_append);
            GCFStruct_FreeGCFStruct(inst->readResp);
        } else if (BssHfp_SendGCFResp(self, inst->readResp, s_error, s_readErrorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->readResp);
        }
        inst->readResp = 0;
        internStarRec_PAL_free(inst->readBuf);
        inst->readBuf = 0;
    }
    if (inst->mq != 0) {
        MsgQueue_GetStatus(inst->mq, &st);
        while (st.count > 0) {
            StarRec_PAL_MsgQueueReceive(inst->mq, &msg);
            internStarRec_PAL_free(msg->data);
            msg->data = 0;
            msg->len = 0;
            internStarRec_PAL_free(msg);
            msg = 0;
            MsgQueue_GetStatus(inst->mq, &st);
        }
        inst->pending = 0;
    }
    if (inst->features.resp != 0 && except != inst->features.resp) {
        if (BssHfp_SendFeaturesResp(self, inst->features.resp, 0, 0, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_features);
            GCFStruct_FreeGCFStruct(inst->features.resp);
        }
        inst->features.resp = 0;
        if (inst->features.buf != 0) {
            internStarRec_PAL_free(inst->features.buf);
            inst->features.buf = 0;
            inst->features.arg = 0;
        }
    }
}
