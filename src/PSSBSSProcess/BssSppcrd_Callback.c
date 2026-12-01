/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int max;
};

struct BssSppcrd {
    void *owner;
    int pad04[4];
    void *codec;
};

struct BssSppcrdReadData {
    char *data;
    int len;
};

struct BssSppcrdEvent {
    int type;
    union {
        unsigned int reason;
        struct {
            void *data;
            int len;
        } rx;
        unsigned int mode;
    } u;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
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
    char pade8[0x108 - 0xe8];
    void *modeResp;
    int modeLen;
    char *modeBuf;
    char pad114[0x120 - 0x114];
    int readPending;
    void *queue;
};

extern const char msg_notOpened[] __asm__("s_0837781c");
extern const char msg_evConnected[] __asm__("s_08377848");
extern const char s_error[] __asm__("s_08375904");
extern const char s_errNone[] __asm__("s_083773b0");
extern const char msg_connSend[] __asm__("s_08377864");
extern const char msg_connNoCall[] __asm__("s_083778ac");
extern const char msg_evConnectError[] __asm__("s_083778e0");
extern const char s_errDefault[] __asm__("s_0837590c");
extern const char msg_connErrSend[] __asm__("s_08377900");
extern const char msg_evDisconnected[] __asm__("s_0837794c");
extern const char msg_discSend[] __asm__("s_0837796c");
extern const char s_result[] __asm__("s_08375d38");
extern const char s_disconnected[] __asm__("s_083779b8");
extern const char msg_createEvnt[] __asm__("s_083779d0");
extern const char s_handle[] __asm__("s_08375dec");
extern const char msg_appendInt[] __asm__("s_08377a08");
extern const char s_reasonRemote[] __asm__("s_08377a40");
extern const char s_reasonLinkLoss[] __asm__("s_08377a6c");
extern const char s_reasonLocal[] __asm__("s_08377a8c");
extern const char s_reasonOther[] __asm__("s_08377ab4");
extern const char s_reason[] __asm__("s_08377ad0");
extern const char msg_appendIdent[] __asm__("s_08377ad8");
extern const char msg_send2Router[] __asm__("s_08377b14");
extern const char msg_evScoConnected[] __asm__("s_08377b58");
extern const char msg_scoSend[] __asm__("s_08377b78");
extern const char s_connectedSco[] __asm__("s_08377bc4");
extern const char msg_evScoConnectError[] __asm__("s_08377be0");
extern const char msg_scoErrSend[] __asm__("s_08377c04");
extern const char msg_scoErrNoCall[] __asm__("s_08377c54");
extern const char msg_evScoDisconnected[] __asm__("s_08377c90");
extern const char msg_scoDiscSend[] __asm__("s_08377cb4");
extern const char s_disconnectedSco[] __asm__("s_08377d04");
extern const char msg_evDataSent[] __asm__("s_08377d20");
extern const char msg_evDataSendError[] __asm__("s_08377d98");
extern const char s_writeErrDefault[] __asm__("s_08375968");
extern const char msg_writeErrSend[] __asm__("s_08377dbc");
extern const char msg_evDataReceived[] __asm__("s_08377e0c");
extern const char msg_getStatus[] __asm__("s_08377e2c");
extern const char msg_callocData[] __asm__("s_08377e60");
extern const char msg_callocByte[] __asm__("s_08377ea4");
extern const char msg_sendMsg[] __asm__("s_08377ee4");
extern const char msg_queueFull[] __asm__("s_08377f18");
extern const char msg_receive[] __asm__("s_08377f54");
extern const char msg_encode[] __asm__("s_08377f8c");
extern const char msg_callocString[] __asm__("s_08377fc8");
extern const char s_data[] __asm__("s_0837597c");
extern const char msg_appendString[] __asm__("s_08378008");
extern const char s_readLeak[] __asm__("s_083776ec");
extern const char msg_readSend[] __asm__("s_08378048");
extern const char s_readNone[] __asm__("s_08377704");
extern const char msg_readInvalid[] __asm__("s_08377750");
extern const char s_writeErrNone[] __asm__("s_08377d3c");
extern const char msg_writeSend[] __asm__("s_08377d50");
extern const char s_mode[] __asm__("s_08376fb8");
extern const char s_modeActive[] __asm__("s_083770a0");
extern const char s_modeSniff[] __asm__("s_083770b8");
extern const char s_modePark[] __asm__("s_083770d0");
extern const char s_modeHold[] __asm__("s_083770e8");
extern const char msg_wrongMode[] __asm__("s_083780d4");
extern const char s_modeChanged[] __asm__("s_083780fc");
extern const char msg_modeSend[] __asm__("s_08378080");
extern const char msg_evModeChangeError[] __asm__("s_08378114");
extern const char msg_modeErrSend[] __asm__("s_08378140");
extern const char msg_unknown[] __asm__("s_08378198");

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int BssSppcrd_SendGCFResp(struct BssSppcrd *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
void BssSppcrd_RespondAllCalls(struct BssSppcrdInst *inst, void *except) __asm__("FUN_081c0d60");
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
int StarRec_PAL_MsgQueueReceive(void *q, struct BssSppcrdReadData **msg) __asm__("FUN_08047adc");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen)
    __asm__("FUN_08049244");

int BssSppcrd_Callback(struct BssSppcrdEvent *ev, void *p) __asm__("FUN_081c34bc");

int BssSppcrd_Callback(struct BssSppcrdEvent *ev0, void *p)
{
    register struct BssSppcrdEvent *ev __asm__("r13") = ev0;
    register void *p4 __asm__("r4") = p;
    struct BssSppcrdInst *inst;
    int fail = 0;
    struct BssSppcrd *self = 0;
    struct BssSppcrdReadData *msg = 0;
    int len = 0;
    void *evt = 0;
    struct MsgQueueStatus st;
    const char *reason;
    const char *mode;
    char *codec;
    char *buf;

    if (p != 0) {
        if (((struct BssSppcrdInst *)p)->used == 0)
            CDispatcher_SendError2Router(self->owner, msg_notOpened);
        else {
            inst = p;
            self = inst->self;
            switch (ev->type) {
            case 2:
                CDispatcher_SendInfo2Router(self->owner, msg_evConnected);
                inst->connected = 1;
                if (inst->connResp != 0) {
                    if (BssSppcrd_SendGCFResp(self, inst->connResp, s_error, s_errNone) != 0) {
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
            case 3:
                CDispatcher_SendInfo2Router(self->owner, msg_evConnectError);
                if (BssSppcrd_SendGCFResp(self, inst->connResp, s_error, s_errDefault) != 0) {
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
            case 5:
                inst->connected = 0;
                CDispatcher_SendInfo2Router(self->owner, msg_evDisconnected);
                if (inst->discResp != 0) {
                    if (BssSppcrd_SendGCFResp(self, inst->discResp, s_error, s_errNone) != 0) {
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
                    if (BssSppcrd_SendGCFResp(self, inst->closeResp, s_result, s_errNone) != 0) {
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
                            reason = s_reasonLocal;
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
                BssSppcrd_RespondAllCalls(inst, 0);
                break;
            case 10:
                CDispatcher_SendInfo2Router(self->owner, msg_evScoConnected);
                if (inst->scoResp != 0) {
                    if (BssSppcrd_SendGCFResp(self, inst->scoResp, s_error, s_errNone) != 0) {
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
            case 11:
                CDispatcher_SendInfo2Router(self->owner, msg_evScoConnectError);
                if (inst->scoResp != 0) {
                    if (BssSppcrd_SendGCFResp(self, inst->scoResp, s_error, s_errDefault) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_scoErrSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->scoResp);
                    inst->scoResp = 0;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_scoErrNoCall);
                break;
            case 12:
                CDispatcher_SendInfo2Router(self->owner, msg_evScoDisconnected);
                if (inst->scoDiscResp != 0) {
                    if (BssSppcrd_SendGCFResp(self, inst->scoDiscResp, s_error, s_errNone) != 0) {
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
            case 6:
                CDispatcher_SendInfo2Router(self->owner, msg_evDataSent);
                if (BssSppcrd_SendGCFResp(self, inst->writeResp, s_error, s_writeErrNone) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_writeSend);
                    fail = 1;
                }
                if (fail)
                    GCFStruct_FreeGCFStruct(inst->writeResp);
                inst->writeResp = 0;
                internStarRec_PAL_free(inst->writeBuf);
                inst->writeBuf = 0;
                inst->writeLen = 0;
                break;
            case 7:
                CDispatcher_SendInfo2Router(self->owner, msg_evDataSendError);
                if (BssSppcrd_SendGCFResp(self, inst->writeResp, s_error, s_writeErrDefault) != 0) {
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
            case 8:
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
                                if (BssSppcrd_SendGCFResp(self, inst->readResp, s_error, s_readLeak) != 0) {
                                    CDispatcher_SendError2Router(self->owner, msg_readSend);
                                    fail = 1;
                                }
                            } else if (BssSppcrd_SendGCFResp(self, inst->readResp, s_error, s_readNone) != 0) {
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
                {
                    register unsigned long pbc __asm__("r8") = 0xbc;
                    void (*fn)(void *);
                    __asm__ volatile ("" : "+r"(pbc));
                    fn = internStarRec_PAL_free;
                    __asm__ ("" : "+r"(pbc) : "r"(fn));
                    pbc += (unsigned long)inst;
                    fn(*(char **)(pbc + 40));
                    {
                        register int o120 __asm__("r0") = 0x120;
                        register int z __asm__("r2");
                        __asm__ ("" : "+r"(o120));
                        z = 0;
                        __asm__ ("" : "+r"(z) : "r"(o120));
                        *(char **)(pbc + 40) = (char *)z;
                        *(int *)((char *)inst + o120) = z;
                    }
                }

                break;
            case 14:
                if (inst->modeResp != 0 && p4 != inst->modeResp) {
                    if (BssSppcrd_SendGCFResp(self, inst->modeResp, s_error, s_errNone) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_modeSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->modeResp);
                    inst->modeResp = 0;
                    internStarRec_PAL_free(inst->modeBuf);
                    inst->modeBuf = 0;
                    inst->modeLen = 0;
                    break;
                }
                {
                    register unsigned int mode_v __asm__("r4") = ev->u.mode;
                    __asm__ ("" : "+r"(mode_v));
                    switch (mode_v) {
                case 0:
                    mode = s_modeActive;
                    break;
                case 1:
                    mode = s_modeSniff;
                    break;
                case 2:
                    mode = s_modePark;
                    break;
                case 3:
                    mode = s_modeHold;
                    break;
                default:
                    CDispatcher_SendError2Router(self->owner, msg_wrongMode);
                    break;
                }
                }
                if (GCFStruct_CreateEvnt(inst->name, s_modeChanged, &evt) != 0)
                    CDispatcher_SendError2Router(self->owner, msg_createEvnt);
                else {
                    if (GCFStruct_AppendIntFV(evt, s_handle, inst->id) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_appendInt);
                        fail = 1;
                    } else if (GCFStruct_AppendStringFV(evt, s_mode, mode) != 0) {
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
            case 13:
                if (inst->modeResp != 0 && p != inst->modeResp) {
                    CDispatcher_SendInfo2Router(self->owner, msg_evModeChangeError);
                    if (BssSppcrd_SendGCFResp(self, inst->modeResp, s_error, s_errDefault) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_modeErrSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->modeResp);
                    inst->modeResp = 0;
                    internStarRec_PAL_free(inst->modeBuf);
                    inst->modeBuf = 0;
                    inst->modeLen = 0;
                    break;
                }
                CDispatcher_SendInfo2Router(self->owner, msg_unknown);
                break;
            default:
                CDispatcher_SendInfo2Router(self->owner, msg_unknown);
                break;
            }
        }
    }
    return 1;
}
