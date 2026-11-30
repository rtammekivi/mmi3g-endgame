/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbap {
    void *owner;
    int pad04[3];
    void *codec;
};

struct BssPbapEvent {
    int type;
    union {
        unsigned int reason;
        struct {
            void *data;
            unsigned int len;
        } rx;
        struct {
            int userid;
            char *realm;
        } auth;
        struct {
            unsigned short maxCount;
            unsigned char format;
        } params;
    } u;
};

struct BssPbapCall {
    void *resp;
    int len;
    char *buf;
    char pad0c[0x22 - 0xc];
    unsigned short maxCount;
    unsigned char format;
    char pad25[0x28 - 0x25];
    char *codec;
    char pad2c[0x3c - 0x2c];
};

struct BssPbapInst {
    struct BssPbap *self;
    int id;
    int used;
    int connected;
    void *io;
    char *name;
    char pad18[0x90 - 0x18];
    struct BssPbapCall connect;
    struct BssPbapCall disconnect;
    struct BssPbapCall abort;
    struct BssPbapCall read;
    struct BssPbapCall pullPhoneBook;
    struct BssPbapCall pullvCardListing;
    struct BssPbapCall pullvCardEntry;
    struct BssPbapCall setPhoneBook;
    struct BssPbapCall auth;
    int readPending;
    char rxBuf[0xa6c];
    unsigned int rxLen;
    int pending;
};

extern const char s_result[] __asm__("s_0837139c");
extern const char s_errDefault[] __asm__("s_083713a4");
extern const char s_data[] __asm__("s_083713f8");
extern const char s_error[] __asm__("s_08371440");
extern const char s_readErrDefault[] __asm__("s_08371448");
extern const char s_handle[] __asm__("s_0837161c");
extern const char s_ok[] __asm__("s_0837233c");
extern const char s_errAborted[] __asm__("s_08372468");
extern const char msg_appendString[] __asm__("s_08372480");
extern const char msg_readSend[] __asm__("s_083724bc");
extern const char s_readLeak[] __asm__("s_083725ac");
extern const char s_readNone[] __asm__("s_083725c4");
extern const char msg_notOpened[] __asm__("s_083726c4");
extern const char msg_evConnected[] __asm__("s_083726f0");
extern const char msg_connSend[] __asm__("s_0837270c");
extern const char msg_connNoCall[] __asm__("s_08372750");
extern const char msg_evConnectError[] __asm__("s_08372780");
extern const char s_errUnauthorized[] __asm__("s_083727a0");
extern const char s_errServiceUnavailable[] __asm__("s_083727bc");
extern const char s_errForbidden[] __asm__("s_083727e0");
extern const char msg_connErrSend[] __asm__("s_083727fc");
extern const char msg_connErrNoCall[] __asm__("s_08372844");
extern const char msg_evDisconnected[] __asm__("s_08372878");
extern const char msg_discSend[] __asm__("s_08372898");
extern const char s_disconnected[] __asm__("s_083728e0");
extern const char msg_createEvnt[] __asm__("s_083728f8");
extern const char msg_appendInt[] __asm__("s_0837292c");
extern const char s_reasonLocal[] __asm__("s_08372964");
extern const char s_reasonOther[] __asm__("s_0837298c");
extern const char s_reason[] __asm__("s_083729a8");
extern const char msg_appendIdent[] __asm__("s_083729b0");
extern const char msg_send2Router[] __asm__("s_083729e8");
extern const char msg_evDataReceived[] __asm__("s_08372a28");
extern const char msg_queueFull[] __asm__("s_08372a48");
extern const char msg_encode[] __asm__("s_08372a80");
extern const char msg_callocString[] __asm__("s_08372abc");
extern const char msg_readInvalid[] __asm__("s_08372af8");
extern const char msg_evPullComplete[] __asm__("s_08372b28");
extern const char msg_pullNoCall[] __asm__("s_08372b48");
extern const char msg_pullSend[] __asm__("s_08372b7c");
extern const char msg_evPullError[] __asm__("s_08372bc4");
extern const char s_errNotAcceptable[] __asm__("s_08372be4");
extern const char s_errBadRequest[] __asm__("s_08372c04");
extern const char s_errNotFound[] __asm__("s_08372c20");
extern const char s_errPreconditionFailed[] __asm__("s_08372c3c");
extern const char s_errNotImplemented[] __asm__("s_08372c60");
extern const char s_errDatabaseLocked[] __asm__("s_08372c80");
extern const char s_errLinkDisconnected[] __asm__("s_08372ca0");
extern const char msg_pullErrUnknown[] __asm__("s_08372cc4");
extern const char msg_pullErrSend[] __asm__("s_08372d04");
extern const char msg_pullErrNoCall[] __asm__("s_08372d48");
extern const char msg_evSetFolderComplete[] __asm__("s_08372d7c");
extern const char msg_evSetFolderError[] __asm__("s_08372da8");
extern const char msg_evParamsReceived[] __asm__("s_08372dd0");
extern const char msg_evAborted[] __asm__("s_08372df8");
extern const char msg_abortSend[] __asm__("s_08372e14");
extern const char msg_abortNoCall[] __asm__("s_08372e58");
extern const char msg_noDeviceName[] __asm__("s_08372e88");
extern const char msg_evAuthRequired[] __asm__("s_08372ec8");
extern const char s_authRequired[] __asm__("s_08372ef4");
extern const char s_false[] __asm__("s_08372f18");
extern const char s_true[] __asm__("s_08372f20");
extern const char s_useridRequired[] __asm__("s_08372f28");
extern const char s_realm[] __asm__("s_08372f38");
extern const char msg_appendStringFV[] __asm__("s_08372f40");
extern const char msg_evAuthComplete[] __asm__("s_08372f78");
extern const char msg_authNoCall[] __asm__("s_08372fa8");
extern const char msg_evAuthError[] __asm__("s_08372fec");
extern const char msg_unknown[] __asm__("s_08373018");
extern const char d_08370dde[] __asm__("d_08370dde");

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int BssPbap_SendGCFResp(struct BssPbap *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bb844");
int BssPbap_SendGCFResp2(struct BssPbap *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bc46c");
void BssPbap_RespondAllCalls(struct BssPbapInst *inst, void *except) __asm__("FUN_081bb8b4");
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

int BssPbap_Callback(struct BssPbapEvent *ev, void *p) __asm__("FUN_081bd854");

int BssPbap_Callback(struct BssPbapEvent *ev, void *p)
{
    int ret = 0;
    int fail = 0;
    struct BssPbap *self = 0;
    int len = 0;
    void *evt = 0;
    struct BssPbapInst *inst;
    
    const char *err;
    const char *reason;
    const char *res;
    char *codec;
    char *buf;
    int rc;

    if (p != 0) {
        if (((struct BssPbapInst *)p)->used == 0)
            CDispatcher_SendError2Router(self->owner, msg_notOpened);
        else {
            inst = p;
            self = inst->self;
            switch (ev->type) {
            case 1:
                CDispatcher_SendInfo2Router(self->owner, msg_evConnected);
                inst->connected = 1;
                if (inst->connect.resp != 0) {
                    if (BssPbap_SendGCFResp(self, inst->connect.resp, s_result, s_ok) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_connSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->connect.resp);
                    inst->connect.resp = 0;
                    internStarRec_PAL_free(inst->connect.buf);
                    inst->connect.buf = 0;
                    inst->connect.len = 0;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_connNoCall);
                break;
            case 2:
                CDispatcher_SendInfo2Router(self->owner, msg_evConnectError);
                if (inst->connect.resp != 0) {
                    switch (ev->u.reason) {
                    case 0x41:
                        res = s_errUnauthorized;
                        break;
                    case 1:
                        res = s_errServiceUnavailable;
                        break;
                    case 0x43:
                        res = s_errForbidden;
                        break;
                    default:
                        res = s_errDefault;
                        break;
                    }
                    if (BssPbap_SendGCFResp(self, inst->connect.resp, s_result, res) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_connErrSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->connect.resp);
                    inst->connect.resp = 0;
                    internStarRec_PAL_free(inst->connect.buf);
                    inst->connect.buf = 0;
                    inst->connect.len = 0;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_connErrNoCall);
                break;
            case 3:
                inst->connected = 0;
                CDispatcher_SendInfo2Router(self->owner, msg_evDisconnected);
                if (inst->disconnect.resp != 0) {
                    if (BssPbap_SendGCFResp(self, inst->disconnect.resp, s_result, s_ok) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_discSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->disconnect.resp);
                    inst->disconnect.resp = 0;
                    internStarRec_PAL_free(inst->disconnect.buf);
                    inst->disconnect.buf = 0;
                    inst->disconnect.len = 0;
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
                BssPbap_RespondAllCalls(inst, 0);
                break;
            case 6:
                CDispatcher_SendInfo2Router(self->owner, msg_evDataReceived);
                
                if (inst->rxLen + ev->u.rx.len <= sizeof(inst->rxBuf)) {
                    StarRec_PAL_memcpy(&inst->rxBuf[inst->rxLen], ev->u.rx.data, ev->u.rx.len);
                    inst->rxLen = inst->rxLen + ev->u.rx.len;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_queueFull);
                if (inst->readPending != 1)
                    break;
                codec = inst->read.codec;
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
                        if (GCFStruct_AppendStringFV(inst->read.resp, s_data, buf) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_appendString);
                            fail = 1;
                        } else {
                            if (len - 1 != StarRec_PAL_strlen(buf))
                                rc = BssPbap_SendGCFResp(self, inst->read.resp, s_error, s_readLeak);
                            else
                                rc = BssPbap_SendGCFResp(self, inst->read.resp, s_error, s_readNone);
                            if (rc != 0) {
                                CDispatcher_SendError2Router(self->owner, msg_readSend);
                                fail = 1;
                            }
                        }
                        internStarRec_PAL_free(buf);
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->read.resp);
                    inst->read.resp = 0;
                    inst->rxLen = 0;
                    ret = 1;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_readInvalid);
                internStarRec_PAL_free(inst->read.codec);
                inst->read.codec = 0;
                inst->readPending = 0;
                break;
            case 11:
                CDispatcher_SendInfo2Router(self->owner, msg_evPullComplete);
                if (inst->pullPhoneBook.resp == 0 && inst->pullvCardListing.resp == 0 && inst->pullvCardEntry.resp == 0)
                    CDispatcher_SendError2Router(self->owner, msg_pullNoCall);
                else if (inst->rxLen == 0) {
                    struct BssPbapCall *call;

                    if (inst->readPending != 0 && inst->read.resp != 0) {
                        if (GCFStruct_AppendStringFV(inst->read.resp, s_data, d_08370dde + 2) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_appendString);
                            fail = 1;
                        } else if (BssPbap_SendGCFResp(self, inst->read.resp, s_error, s_readNone) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_readSend);
                            fail = 1;
                        }
                        if (fail)
                            GCFStruct_FreeGCFStruct(inst->read.resp);
                        inst->read.resp = 0;
                        inst->readPending = 0;
                        if (inst->read.codec != 0) {
                            internStarRec_PAL_free(inst->read.codec);
                            inst->read.codec = 0;
                        }
                    }
                    call = 0;
                    if (inst->pullPhoneBook.resp != 0)
                        call = &inst->pullPhoneBook;
                    else if (inst->pullvCardListing.resp != 0)
                        call = &inst->pullvCardListing;
                    else if (inst->pullvCardEntry.resp != 0)
                        call = &inst->pullvCardEntry;
                    if (call != 0) {
                        if (BssPbap_SendGCFResp(self, call->resp, s_result, s_ok) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_pullSend);
                            fail = 1;
                        }
                        if (fail)
                            GCFStruct_FreeGCFStruct(call->resp);
                        call->resp = 0;
                        internStarRec_PAL_free(call->buf);
                        call->buf = 0;
                        call->len = 0;
                    }
                } else
                    inst->pending = 1;
                break;
            case 12: {
                struct BssPbapCall *call;

                CDispatcher_SendInfo2Router(self->owner, msg_evPullError);
                inst->rxLen = 0;
                if (inst->read.resp != 0) {
                    if (GCFStruct_AppendStringFV(inst->read.resp, s_data, d_08370dde + 2) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_appendString);
                        fail = 1;
                    } else if (BssPbap_SendGCFResp(self, inst->read.resp, s_error, s_readErrDefault) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_readSend);
                        fail = 1;
                    }
                }
                if (fail)
                    GCFStruct_FreeGCFStruct(inst->read.resp);
                inst->read.resp = 0;
                call = 0;
                if (inst->pullPhoneBook.resp != 0)
                    call = &inst->pullPhoneBook;
                else if (inst->pullvCardListing.resp != 0)
                    call = &inst->pullvCardListing;
                else if (inst->pullvCardEntry.resp != 0)
                    call = &inst->pullvCardEntry;
                if (call != 0) {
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
                    if (BssPbap_SendGCFResp(self, call->resp, s_result, err) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_pullErrSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(call->resp);
                    call->resp = 0;
                    internStarRec_PAL_free(call->buf);
                    call->buf = 0;
                    call->len = 0;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_pullErrNoCall);
                break;
            }
            case 13:
                CDispatcher_SendInfo2Router(self->owner, msg_evSetFolderComplete);
                if (inst->setPhoneBook.resp != 0) {
                    struct BssPbapCall *call = &inst->setPhoneBook;
                    if (BssPbap_SendGCFResp(self, call->resp, s_result, s_ok) != 0)
                        fail = 1;
                    if (fail)
                        GCFStruct_FreeGCFStruct(call->resp);
                    call->resp = 0;
                    internStarRec_PAL_free(call->buf);
                    call->buf = 0;
                    call->len = 0;
                }
                break;
            case 14:
                CDispatcher_SendInfo2Router(self->owner, msg_evSetFolderError);
                if (inst->setPhoneBook.resp != 0) {
                    struct BssPbapCall *call = &inst->setPhoneBook;
                    if (BssPbap_SendGCFResp(self, call->resp, s_result, s_errDefault) != 0)
                        fail = 1;
                    if (fail)
                        GCFStruct_FreeGCFStruct(call->resp);
                    call->resp = 0;
                    internStarRec_PAL_free(call->buf);
                    call->buf = 0;
                    call->len = 0;
                }
                break;
            case 7:
                CDispatcher_SendInfo2Router(self->owner, msg_evParamsReceived);
                if (inst->pullPhoneBook.resp != 0) {
                    inst->pullPhoneBook.maxCount = ev->u.params.maxCount;
                    inst->pullPhoneBook.format = ev->u.params.format;
                } else if (inst->pullvCardListing.resp != 0) {
                    inst->pullvCardListing.maxCount = ev->u.params.maxCount;
                    inst->pullvCardListing.format = ev->u.params.format;
                }
                break;
            case 18: {
                struct BssPbapCall *call;

                CDispatcher_SendInfo2Router(self->owner, msg_evAborted);
                inst->connected = 1;
                if (inst->abort.resp != 0) {
                    if (BssPbap_SendGCFResp(self, inst->abort.resp, s_result, s_ok) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_abortSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(inst->abort.resp);
                    inst->abort.resp = 0;
                    internStarRec_PAL_free(inst->abort.buf);
                    inst->abort.buf = 0;
                    inst->abort.len = 0;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_abortNoCall);
                inst->rxLen = 0;
                call = 0;
                if (inst->pullPhoneBook.resp != 0)
                    call = &inst->pullPhoneBook;
                else if (inst->pullvCardListing.resp != 0)
                    call = &inst->pullvCardListing;
                else if (inst->pullvCardEntry.resp != 0)
                    call = &inst->pullvCardEntry;
                if (call != 0) {
                    if (BssPbap_SendGCFResp(self, call->resp, s_result, s_errAborted) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_abortSend);
                        fail = 1;
                    }
                    if (fail)
                        GCFStruct_FreeGCFStruct(call->resp);
                    call->resp = 0;
                    internStarRec_PAL_free(call->buf);
                    call->buf = 0;
                    call->len = 0;
                }
                break;
            }
            case 15:
                if (inst->name == 0)
                    CDispatcher_SendError2Router(self->owner, msg_noDeviceName);
                else {
                    CDispatcher_SendInfo2Router(self->owner, msg_evAuthRequired);
                    if (GCFStruct_CreateEvnt(inst->name, s_authRequired, &evt) != 0)
                        CDispatcher_SendError2Router(self->owner, msg_createEvnt);
                    else {
                        if (GCFStruct_AppendIntFV(evt, s_handle, inst->id) != 0) {
                            CDispatcher_SendError2Router(self->owner, msg_appendInt);
                            fail = 1;
                        } else {
                            reason = ev->u.auth.userid == 0 ? s_false : s_true;
                            if (GCFStruct_AppendIdentFV(evt, s_useridRequired, reason) != 0) {
                                CDispatcher_SendError2Router(self->owner, msg_appendIdent);
                                fail = 1;
                            } else if (GCFStruct_AppendStringFV(evt, s_realm, ev->u.auth.realm) != 0) {
                                CDispatcher_SendError2Router(self->owner, msg_appendStringFV);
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
                }
                break;
            case 16:
                CDispatcher_SendInfo2Router(self->owner, msg_evAuthComplete);
                if (inst->auth.resp != 0) {
                    BssPbap_SendGCFResp2(self, inst->auth.resp, s_result, s_ok);
                    inst->auth.resp = 0;
                } else
                    CDispatcher_SendError2Router(self->owner, msg_authNoCall);
                break;
            case 17:
                CDispatcher_SendInfo2Router(self->owner, msg_evAuthError);
                if (inst->auth.resp != 0) {
                    BssPbap_SendGCFResp2(self, inst->auth.resp, s_result, s_errUnauthorized);
                    inst->auth.resp = 0;
                }
                break;
            case 8:
                break;
            default:
                CDispatcher_SendInfo2Router(self->owner, msg_unknown);
                break;
            }
        }
    }
    return ret;
}
