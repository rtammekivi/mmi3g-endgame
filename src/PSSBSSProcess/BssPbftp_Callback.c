/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbftp {
    void *owner;
    int pad04[3];
    void *codec;
};

struct BssPbftpEvent {
    int type;
    union {
        unsigned int reason;
        struct {
            void *data;
            unsigned int len;
        } rx;
    } u;
};

struct BssPbftpInst {
    struct BssPbftp *self;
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
    void *pullResp;
    int pullArg;
    char *pullBuf;
    char pad84[0x90 - 0x84];
    void *abortResp;
    int abortLen;
    char *abortBuf;
    char pad9c[0xa8 - 0x9c];
    void *readResp;
    char padac[0xb4 - 0xac];
    char *readCodec;
    char padb8[0xc0 - 0xb8];
    int readPending;
    char rxBuf[0xa6c];
    unsigned int rxLen;
    int pending;
};

extern const char msg_notOpened[] __asm__("s_08374838");
extern const char msg_evConnected[] __asm__("s_08374864");
extern const char s_error[] __asm__("s_08373514");
extern const char s_ok[] __asm__("s_08374494");
extern const char msg_connSend[] __asm__("s_08374880");
extern const char msg_connNoCall[] __asm__("s_083748c8");
extern const char msg_evConnectError[] __asm__("s_083748fc");
extern const char s_errDefault[] __asm__("s_0837351c");
extern const char msg_connErrSend[] __asm__("s_0837491c");
extern const char msg_evDisconnected[] __asm__("s_08374968");
extern const char msg_discSend[] __asm__("s_08374988");
extern const char s_disconnected[] __asm__("s_083749d0");
extern const char msg_createEvnt[] __asm__("s_083749e8");
extern const char s_handle[] __asm__("s_0837379c");
extern const char msg_appendInt[] __asm__("s_08374a20");
extern const char s_reasonLocal[] __asm__("s_08374a58");
extern const char s_reasonOther[] __asm__("s_08374a80");
extern const char s_reason[] __asm__("s_08374a9c");
extern const char msg_appendIdent[] __asm__("s_08374aa4");
extern const char msg_send2Router[] __asm__("s_08374adc");
extern const char msg_evDataReceived[] __asm__("s_08374b20");
extern const char msg_queueFull[] __asm__("s_08374b40");
extern const char msg_encode[] __asm__("s_08374b78");
extern const char msg_callocString[] __asm__("s_08374bb4");
extern const char s_data[] __asm__("s_08373574");
extern const char msg_appendString[] __asm__("s_08374628");
extern const char s_readLeak[] __asm__("s_0837475c");
extern const char s_readNone[] __asm__("s_08374774");
extern const char msg_readSend[] __asm__("s_08374668");
extern const char msg_readInvalid[] __asm__("s_08374bf0");
extern const char msg_evPullComplete[] __asm__("s_08374c20");
extern const char msg_pullNoCall[] __asm__("s_08374c40");
extern const char d_08373157[] __asm__("d_08373157");
extern const char s_result[] __asm__("s_08374608");
extern const char msg_pullSend[] __asm__("s_08374c78");
extern const char msg_evPullError[] __asm__("s_08374cc0");
extern const char s_readErrDefault[] __asm__("s_083735bc");
extern const char s_errNotAcceptable[] __asm__("s_08374ce0");
extern const char s_errUnauthorized[] __asm__("s_08374d00");
extern const char s_errBadRequest[] __asm__("s_08374d20");
extern const char s_errForbidden[] __asm__("s_08374d3c");
extern const char s_errNotFound[] __asm__("s_08374d58");
extern const char s_errServiceUnavailable[] __asm__("s_08374d74");
extern const char s_errPreconditionFailed[] __asm__("s_08374d98");
extern const char s_errNotImplemented[] __asm__("s_08374dbc");
extern const char s_errDatabaseLocked[] __asm__("s_08374ddc");
extern const char s_errLinkDisconnected[] __asm__("s_08374dfc");
extern const char msg_pullErrUnknown[] __asm__("s_08374e20");
extern const char msg_pullErrSend[] __asm__("s_08374e60");
extern const char msg_pullErrNoCall[] __asm__("s_08374ea8");
extern const char msg_evAborted[] __asm__("s_08374edc");
extern const char msg_abortSend[] __asm__("s_08374ef8");
extern const char msg_abortNoCall[] __asm__("s_08374f3c");
extern const char s_errAborted[] __asm__("s_08374610");
extern const char msg_unknown[] __asm__("s_08374f6c");

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int BssPbftp_SendGCFResp(struct BssPbftp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bebfc");
void BssPbftp_RespondAllCalls(struct BssPbftpInst *inst, void *except) __asm__("FUN_081bec80");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen)
    __asm__("FUN_08049244");

int BssPbftp_Callback(struct BssPbftpEvent *ev, void *p) __asm__("FUN_081c03ac");

int BssPbftp_Callback(struct BssPbftpEvent *ev, void *p)
{
    int ret = 0;
    int fail = 0;
    struct BssPbftp *self = 0;
    int len = 0;
    void *evt = 0;
    struct BssPbftpInst *inst;
    const char *err;
    const char *reason;
    char *codec;
    char *buf;
    int rc;

    if (p != 0) {
        if (((struct BssPbftpInst *)p)->used == 0)
            CDispatcher_SendError2Router(self->owner, msg_notOpened);
        else {
            inst = p;
            self = inst->self;
            switch (ev->type) {
            case 1:
                CDispatcher_SendInfo2Router(self->owner, msg_evConnected);
                inst->connected = 1;
                if (inst->connResp != 0) {
                    if (BssPbftp_SendGCFResp(self, inst->connResp, s_error, s_ok) != 0) {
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
            case 2:
                CDispatcher_SendInfo2Router(self->owner, msg_evConnectError);
                if (BssPbftp_SendGCFResp(self, inst->connResp, s_error, s_errDefault) != 0) {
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
            case 3:
                inst->connected = 0;
                CDispatcher_SendInfo2Router(self->owner, msg_evDisconnected);
                if (inst->discResp != 0) {
                    if (BssPbftp_SendGCFResp(self, inst->discResp, s_error, s_ok) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_discSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->discResp);
                    inst->discResp = 0;
                    internStarRec_PAL_free(inst->discBuf);
                    inst->discBuf = 0;
                    inst->discLen = 0;
                } else if (GCFStruct_CreateEvnt(inst->name, s_disconnected, &evt) != 0)
                    CDispatcher_SendError2Router(self->owner, msg_createEvnt);
                else {
                    if (GCFStruct_AppendIntFV(evt, s_handle, inst->id) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_appendInt);
                        fail = 1;
                    } else {
                        reason = ev->u.reason == 2 ? s_reasonLocal : s_reasonOther;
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
                BssPbftp_RespondAllCalls(inst, 0);
                break;
            case 6:
                CDispatcher_SendInfo2Router(self->owner, msg_evDataReceived);
                __asm__ volatile ("" : : "r" (fail));
                if (inst->rxLen + ev->u.rx.len <= sizeof(inst->rxBuf)) {
                    StarRec_PAL_memcpy(&inst->rxBuf[inst->rxLen], ev->u.rx.data, ev->u.rx.len);
                    inst->rxLen = inst->rxLen + ev->u.rx.len;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_queueFull);
                if (inst->readPending != 1)
                    break;
                codec = inst->readCodec;
                if (inst->rxLen != 0) {
                    if (StarRec_StrCodecMgrEncode(self->codec, codec, inst->rxBuf, inst->rxLen, 0, &len) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_encode);
                        fail = 1;
                    } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
                        CDispatcher_SendError2Router(self->owner, msg_callocString);
                        fail = 1;
                    } else if (StarRec_StrCodecMgrEncode(self->codec, codec, inst->rxBuf, inst->rxLen, buf, &len) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_encode);
                        internStarRec_PAL_free(buf);
                        fail = 1;
                    } else {
                        if (GCFStruct_AppendStringFV(inst->readResp, s_data, buf) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_appendString);
                            fail = 1;
                        } else {
                            if (len - 1 != StarRec_PAL_strlen(buf))
                                rc = BssPbftp_SendGCFResp(self, inst->readResp, s_error, s_readLeak);
                            else
                                rc = BssPbftp_SendGCFResp(self, inst->readResp, s_error, s_readNone);
                            if (rc != 0) {
                                CDispatcher_SendError2Router(self->owner, msg_readSend);
                                fail = 1;
                            }
                        }
                        internStarRec_PAL_free(buf);
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->readResp);
                    inst->readResp = 0;
                    inst->rxLen = 0;
                    ret = 1;

                } else
                    CDispatcher_SendError2Router(self->owner, msg_readInvalid);
                internStarRec_PAL_free(inst->readCodec);
                inst->readCodec = 0;
                inst->readPending = 0;
                break;
            case 8:
                break;
            case 11:
                CDispatcher_SendInfo2Router(self->owner, msg_evPullComplete);
                if (inst->pullResp == 0)
                    CDispatcher_SendError2Router(self->owner, msg_pullNoCall);
                else if (inst->rxLen == 0) {
                    if (inst->readPending != 0 && inst->readResp != 0) {
                        if (GCFStruct_AppendStringFV(inst->readResp, s_data, d_08373157 + 1) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_appendString);
                            fail = 1;
                        } else if (BssPbftp_SendGCFResp(self, inst->readResp, s_error, s_readNone) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_readSend);
                            fail = 1;
                        }
                        if (fail)
                            GCFStruct_FreeGCFStruct(inst->readResp);
                        inst->readResp = 0;
                        inst->readPending = 0;
                        if (inst->readCodec != 0) {
                            internStarRec_PAL_free(inst->readCodec);
                            inst->readCodec = 0;
                        }
                    }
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
                } else
                    inst->pending = 1;
                break;
            case 12:
                CDispatcher_SendInfo2Router(self->owner, msg_evPullError);
                inst->rxLen = 0;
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
                if (inst->pullResp != 0) {
                    switch (ev->u.reason) {
                    case 0x46:
                        err = s_errNotAcceptable;
                        break;
                    case 0x41:
                        err = s_errUnauthorized;
                        break;
                    case 0x40:
                        err = s_errBadRequest;
                        break;
                    case 0x43:
                        err = s_errForbidden;
                        break;
                    case 0x44:
                        err = s_errNotFound;
                        break;
                    case 0x53:
                        err = s_errServiceUnavailable;
                        break;
                    case 0x4c:
                        err = s_errPreconditionFailed;
                        break;
                    case 0x51:
                        err = s_errNotImplemented;
                        break;
                    case 0x61:
                        err = s_errDatabaseLocked;
                        break;
                    case 0x80:
                        err = s_errLinkDisconnected;
                        break;
                    default:
                        err = s_errDefault;
                        CDispatcher_SendError2Router(self->owner, msg_pullErrUnknown);
                        break;
                    }
                    if (BssPbftp_SendGCFResp(self, inst->pullResp, s_result, err) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_pullErrSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->pullResp);
                    inst->pullResp = 0;
                    internStarRec_PAL_free(inst->pullBuf);
                    inst->pullBuf = 0;
                    inst->pullArg = 0;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_pullErrNoCall);
                break;
            case 18:
                CDispatcher_SendInfo2Router(self->owner, msg_evAborted);
                inst->connected = 1;
                if (inst->abortResp != 0) {
                    if (BssPbftp_SendGCFResp(self, inst->abortResp, s_error, s_ok) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_abortSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->abortResp);
                    inst->abortResp = 0;
                    internStarRec_PAL_free(inst->abortBuf);
                    inst->abortBuf = 0;
                    inst->abortLen = 0;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_abortNoCall);
                inst->rxLen = 0;
                if (inst->pullResp != 0) {
                    if (BssPbftp_SendGCFResp(self, inst->pullResp, s_result, s_errAborted) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_abortSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->pullResp);
                    inst->pullResp = 0;
                    internStarRec_PAL_free(inst->pullBuf);
                    inst->pullBuf = 0;
                    inst->pullArg = 0;
                }
                break;
            default:
                CDispatcher_SendInfo2Router(self->owner, msg_unknown);
                break;
            }
        }
    }
    return ret;
}
