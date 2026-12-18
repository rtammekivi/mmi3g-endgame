/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int max;
};

struct BssHfp {
    void *owner;
    int pad04[4];
    void *codec;
};

struct BssHfpReadData {
    char *data;
    int len;
};

struct BssHfpEvent {
    int type;
    union {
        unsigned int reason;
        struct {
            void *data;
            int len;
        } rx;
        struct {
            unsigned short version;
            int data;
        } feat;
    } u;
};

struct BssHfpInst {
    struct BssHfp *self;
    int id;
    int used;
    int connected;
    void *io;
    char *name;
    char pad18[0x48 - 0x18];
    void *connResp;
    int connLen;
    char *connBuf;
    char pad54[0x60 - 0x54];
    void *discResp;
    int discLen;
    char *discBuf;
    char pad6c[0x78 - 0x6c];
    void *closeResp;
    int closeLen;
    char *closeBuf;
    char pad84[0x90 - 0x84];
    void *scoResp;
    char pad94[0xa8 - 0x94];
    void *scoDiscResp;
    char padac[0xc0 - 0xac];
    void *writeResp;
    int writeLen;
    char *writeBuf;
    char padcc[0xd8 - 0xcc];
    void *readResp;
    char paddc[0xe4 - 0xdc];
    char *readCodec;
    char pade8[0xf0 - 0xe8];
    void *featResp;
    char padf4[0x108 - 0xf4];
    int readPending;
    void *queue;
    char pad110[0x118 - 0x110];
};

extern const char msg_notOpened[] __asm__("s_0836e230");
extern const char msg_evConnected[] __asm__("s_0836e258");
extern const char s_error[] __asm__("s_0836c7f8");
extern const char s_errNone[] __asm__("s_0836de90");
extern const char msg_connSend[] __asm__("s_0836e274");
extern const char msg_connNoCall[] __asm__("s_0836e2b8");
extern const char msg_evConnectError[] __asm__("s_0836e2e8");
extern const char s_errRfcomm[] __asm__("s_0836e308");
extern const char s_errDefault[] __asm__("s_0836c8e0");
extern const char msg_connErrSend[] __asm__("s_0836e320");
extern const char msg_evDisconnected[] __asm__("s_0836e368");
extern const char msg_discSend[] __asm__("s_0836e388");
extern const char s_result[] __asm__("s_0836ded8");
extern const char s_disconnected[] __asm__("s_0836e3cc");
extern const char msg_createEvnt[] __asm__("s_0836e3e4");
extern const char s_handle[] __asm__("s_0836cd50");
extern const char msg_appendInt[] __asm__("s_0836e418");
extern const char s_reasonRemote[] __asm__("s_0836e44c");
extern const char s_reasonLinkLoss[] __asm__("s_0836e478");
extern const char s_reasonOther[] __asm__("s_0836e4c0");
extern const char s_reason[] __asm__("s_0836e4dc");
extern const char msg_appendIdent[] __asm__("s_0836e4e4");
extern const char msg_send2Router[] __asm__("s_0836e51c");
extern const char msg_evScoConnected[] __asm__("s_0836e55c");
extern const char msg_scoSend[] __asm__("s_0836e57c");
extern const char s_connectedSco[] __asm__("s_0836e5c4");
extern const char msg_evScoConnectError[] __asm__("s_0836e5dc");
extern const char msg_scoErrSend[] __asm__("s_0836e600");
extern const char msg_scoErrNoCall[] __asm__("s_0836e64c");
extern const char msg_evScoDisconnected[] __asm__("s_0836e684");
extern const char msg_scoDiscSend[] __asm__("s_0836e6a8");
extern const char s_disconnectedSco[] __asm__("s_0836e6f0");
extern const char msg_evDataSent[] __asm__("s_0836e70c");
extern const char msg_evDataSendError[] __asm__("s_0836e728");
extern const char s_writeErrDefault[] __asm__("s_0836c894");
extern const char msg_writeErrSend[] __asm__("s_0836e74c");
extern const char msg_evDataReceived[] __asm__("s_0836e794");
extern const char msg_getStatus[] __asm__("s_0836e7b4");
extern const char msg_callocData[] __asm__("s_0836e7e8");
extern const char msg_callocByte[] __asm__("s_0836e824");
extern const char msg_sendMsg[] __asm__("s_0836e864");
extern const char msg_queueFull[] __asm__("s_0836e894");
extern const char msg_receive[] __asm__("s_0836e8cc");
extern const char msg_encode[] __asm__("s_0836e900");
extern const char msg_callocString[] __asm__("s_0836e938");
extern const char s_data[] __asm__("s_0836c7b4");
extern const char msg_appendString[] __asm__("s_0836e974");
extern const char s_readLeak[] __asm__("s_0836e160");
extern const char msg_readSend[] __asm__("s_0836e9b0");
extern const char s_readNone[] __asm__("s_0836e178");
extern const char msg_readInvalid[] __asm__("s_0836e1bc");
extern const char msg_evFeatures[] __asm__("s_0836e9e4");
extern const char msg_evFeaturesError[] __asm__("s_0836ea0c");
extern const char s_errNotAvail[] __asm__("s_0836ea38");
extern const char msg_featSend[] __asm__("s_0836e1ec");
extern const char msg_unknown[] __asm__("s_0836ea50");

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int BssHfp_SendGCFResp(struct BssHfp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b51b8");
int BssHfp_SendFeaturesResp(struct BssHfp *self, void *gcf, int version, int data, const char *value)
    __asm__("FUN_081b523c");
void BssHfp_DoWrite(struct BssHfpInst *inst) __asm__("FUN_081b52e8");
void BssHfp_RespondAllCalls(struct BssHfpInst *inst, void *except) __asm__("FUN_081b53e8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int io_close(void *io) __asm__("FUN_081d8098");
int MsgQueue_GetStatus(void *queue, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int StarRec_PAL_MsgQueueReceive(void *q, struct BssHfpReadData **msg) __asm__("FUN_08047adc");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen)
    __asm__("FUN_08049244");

void BssHfp_Callback(struct BssHfpEvent *ev, void *p) __asm__("FUN_081b7210");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);

void BssHfp_Callback(struct BssHfpEvent *ev, void *p)
{
    struct BssHfpInst *inst;
    int fail = 0;
    struct BssHfp *self = 0;
    struct BssHfpReadData *msg = 0;
    int len = 0;
    void *evt = 0;
    struct MsgQueueStatus st;
    const char *reason;
    const char *err;
    char *codec;
    char *buf;

    if (p == 0)
        return;
    if (((struct BssHfpInst *)p)->used == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        return;
    }
    inst = p;
    self = inst->self;
    switch (ev->type) {
    case 0:
        CDispatcher_SendInfo2Router(self->owner, msg_evConnected);
        inst->connected = 1;
        if (inst->connResp != 0) {
            if (BssHfp_SendGCFResp(self, inst->connResp, s_error, s_errNone) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_connSend);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->connResp);
            inst->connResp = 0;
            internStarRec_PAL_free(inst->connBuf);
            inst->connBuf = 0;
            inst->connLen = 0;
        } else
            CDispatcher_SendError2Router(self->owner, msg_connNoCall);
        break;
    case 1:
        CDispatcher_SendInfo2Router(self->owner, msg_evConnectError);
        err = ev->u.reason == 19 ? s_errRfcomm : s_errDefault;
        if (BssHfp_SendGCFResp(self, inst->connResp, s_error, err) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_connErrSend);
            fail = 1;
        }
        if (fail)
            GCFStruct_FreeGCFStruct(inst->connResp);
        inst->connResp = 0;
        internStarRec_PAL_free(inst->connBuf);
        inst->connBuf = 0;
        inst->connLen = 0;
        break;
    case 2:
        inst->connected = 0;
        a2dp_dbg_conn("hfpclose", ev->u.reason, inst->id, inst->discResp != 0 ? 1 : inst->closeResp != 0 ? 2 : 0);
        CDispatcher_SendInfo2Router(self->owner, msg_evDisconnected);
        if (inst->discResp != 0) {
            if (BssHfp_SendGCFResp(self, inst->discResp, s_error, s_errNone) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_discSend);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->discResp);
            inst->discResp = 0;
            internStarRec_PAL_free(inst->discBuf);
            inst->discBuf = 0;
            inst->discLen = 0;
        } else if (inst->closeResp != 0) {
            if (BssHfp_SendGCFResp(self, inst->closeResp, s_result, s_errNone) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_discSend);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->closeResp);
            inst->closeResp = 0;
            internStarRec_PAL_free(inst->closeBuf);
            inst->closeBuf = 0;
            inst->closeLen = 0;
            io_close(inst->io);
            inst->io = 0;
            inst->used = 0;
            inst->connected = 0;
        } else if (GCFStruct_CreateEvnt(inst->name, s_disconnected, &evt) != 0)
            CDispatcher_SendError2Router(self->owner, msg_createEvnt);
        else {
            if (GCFStruct_AppendIntFV(evt, s_handle, inst->id) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_appendInt);
                fail = 1;
            } else {
                switch (ev->u.reason) {
                case 19:
                    reason = s_reasonRemote;
                    break;
                case 8:
                    reason = s_reasonLinkLoss;
                    break;
                case 22:
                    reason = "BSS_DISCONNECT_REASON_LOCAL_TERMINATION";
                    break;
                default:
                    reason = s_reasonOther;
                    break;
                }
                if (GCFStruct_AppendIdentFV(evt, s_reason, reason) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_appendIdent);
                    fail = 1;
                } else if (CDispatcher_SendGCFStruct2Router(self->owner, evt) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_send2Router);
                    fail = 1;
                }
            }
            if (fail)
                GCFStruct_FreeGCFStruct(evt);
            evt = 0;
        }
        BssHfp_RespondAllCalls(inst, 0);
        break;
    case 6:
        CDispatcher_SendInfo2Router(self->owner, msg_evScoConnected);
        if (inst->scoResp != 0) {
            if (BssHfp_SendGCFResp(self, inst->scoResp, s_error, s_errNone) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_scoSend);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->scoResp);
            inst->scoResp = 0;
        } else if (GCFStruct_CreateEvnt(inst->name, s_connectedSco, &evt) != 0)
            CDispatcher_SendError2Router(self->owner, msg_createEvnt);
        else {
            if (GCFStruct_AppendIntFV(evt, s_handle, inst->id) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_appendInt);
                fail = 1;
            } else if (CDispatcher_SendGCFStruct2Router(self->owner, evt) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_send2Router);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(evt);
            evt = 0;
        }
        break;
    case 7:
        CDispatcher_SendInfo2Router(self->owner, msg_evScoConnectError);
        if (inst->scoResp != 0) {
            if (BssHfp_SendGCFResp(self, inst->scoResp, s_error, s_errDefault) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_scoErrSend);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->scoResp);
            inst->scoResp = 0;
        } else
            CDispatcher_SendError2Router(self->owner, msg_scoErrNoCall);
        break;
    case 8:
        CDispatcher_SendInfo2Router(self->owner, msg_evScoDisconnected);
        if (inst->scoDiscResp != 0) {
            if (BssHfp_SendGCFResp(self, inst->scoDiscResp, s_error, s_errNone) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_scoDiscSend);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->scoDiscResp);
            inst->scoDiscResp = 0;
        } else if (GCFStruct_CreateEvnt(inst->name, s_disconnectedSco, &evt) != 0)
            CDispatcher_SendError2Router(self->owner, msg_createEvnt);
        else {
            if (GCFStruct_AppendIntFV(evt, s_handle, inst->id) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_appendInt);
                fail = 1;
            } else if (CDispatcher_SendGCFStruct2Router(self->owner, evt) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_send2Router);
                fail = 1;
            }
            if (fail)
                GCFStruct_FreeGCFStruct(evt);
            evt = 0;
        }
        break;
    case 3:
        CDispatcher_SendInfo2Router(self->owner, msg_evDataSent);
        BssHfp_DoWrite(inst);
        break;
    case 4:
        CDispatcher_SendInfo2Router(self->owner, msg_evDataSendError);
        if (BssHfp_SendGCFResp(self, inst->writeResp, s_error, s_writeErrDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_writeErrSend);
            fail = 1;
        }
        if (fail)
            GCFStruct_FreeGCFStruct(inst->writeResp);
        inst->writeResp = 0;
        internStarRec_PAL_free(inst->writeBuf);
        inst->writeBuf = 0;
        inst->writeLen = 0;
        break;
    case 5:
        CDispatcher_SendInfo2Router(self->owner, msg_evDataReceived);
        if (MsgQueue_GetStatus(inst->queue, &st) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_getStatus);
            fail = 1;
        } else if (st.count < st.max) {
            msg = internStarRec_PAL_calloc(1, 8);
            if (msg == 0) {
                CDispatcher_SendError2Router(self->owner, msg_callocData);
                fail = 1;
            } else {
                msg->data = internStarRec_PAL_calloc(ev->u.rx.len, 1);
                if (msg->data == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_callocByte);
                    fail = 1;
                } else {
                    StarRec_PAL_memcpy(msg->data, ev->u.rx.data, ev->u.rx.len);
                    msg->len = ev->u.rx.len;
                    if (MsgQueue_SendMsg(inst->queue, msg, 0) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_sendMsg);
                        internStarRec_PAL_free(msg->data);
                        msg->data = 0;
                        msg->len = 0;
                        internStarRec_PAL_free(msg);
                        msg = 0;
                        fail = 1;
                    } else
                        msg = 0;
                }
            }
        } else
            CDispatcher_SendError2Router(self->owner, msg_queueFull);
        if (inst->readPending != 1)
            break;
        codec = inst->readCodec;
        if (StarRec_PAL_MsgQueueReceive(inst->queue, &msg) != 0)
            CDispatcher_SendError2Router(self->owner, msg_receive);
        else {
            if (msg != 0) {
                if (StarRec_StrCodecMgrEncode(self->codec, codec, msg->data, msg->len, 0, &len) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_encode);
                    fail = 1;
                } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_callocString);
                    fail = 1;
                } else if (StarRec_StrCodecMgrEncode(self->codec, codec, msg->data, msg->len, buf, &len) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_encode);
                    internStarRec_PAL_free(buf);
                    fail = 1;
                } else {
                    if (GCFStruct_AppendStringFV(inst->readResp, s_data, buf) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_appendString);
                        fail = 1;
                    } else if (len - 1 != StarRec_PAL_strlen(buf)) {
                        if (BssHfp_SendGCFResp(self, inst->readResp, s_error, s_readLeak) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_readSend);
                            fail = 1;
                        }
                    } else if (BssHfp_SendGCFResp(self, inst->readResp, s_error, s_readNone) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_readSend);
                        fail = 1;
                    }
                    internStarRec_PAL_free(buf);
                }
                if (fail)
                    GCFStruct_FreeGCFStruct(inst->readResp);
                inst->readResp = 0;
                internStarRec_PAL_free(msg->data);
                msg->data = 0;
                msg->len = 0;
                internStarRec_PAL_free(msg);
                msg = 0;
            } else
                CDispatcher_SendError2Router(self->owner, msg_readInvalid);
        }
        internStarRec_PAL_free(inst->readCodec);
        inst->readCodec = 0;
        inst->readPending = 0;
        break;
    case 9:
        CDispatcher_SendInfo2Router(self->owner, msg_evFeatures);
        if (inst->featResp == 0)
            break;
        if (BssHfp_SendFeaturesResp(self, inst->featResp, ev->u.feat.version, ev->u.feat.data, s_errNone) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_featSend);
            fail = 1;
        }
        if (fail)
            GCFStruct_FreeGCFStruct(inst->featResp);
        inst->featResp = 0;
        break;
    case 10:
        CDispatcher_SendInfo2Router(self->owner, msg_evFeaturesError);
        if (inst->featResp == 0)
            break;
        if (BssHfp_SendFeaturesResp(self, inst->featResp, 0, 0, s_errNotAvail) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_featSend);
            fail = 1;
        }
        if (fail)
            GCFStruct_FreeGCFStruct(inst->featResp);
        inst->featResp = 0;
        break;
    default:
        CDispatcher_SendInfo2Router(self->owner, msg_unknown);
        break;
    }
}
