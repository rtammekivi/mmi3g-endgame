/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFAddr {
    const char *name;
};

struct GCFStruct {
    int type;
    int pad4;
    int seq;
    struct GCFAddr *src;
    struct GCFAddr *dst;
    int pad14;
    struct GcfNode *fields;
};

struct GcfNode {
    struct GcfNode *next;
    char pad4[16 - 4];
    int type;
    union {
        const char *str;
        struct GcfNode *list;
    } value;
};

struct PhoneMsg {
    char *data;
    unsigned int len;
};

struct PSCFrame {
    char start;
    char version;
    unsigned char typeHigh;
    unsigned char typeLow;
    char seq;
    unsigned char lengthHigh;
    unsigned char lengthLow;
    char data[512];
    char checksum;
    char pad208;
    char valid;
    char pad20a[6];
};

struct PhoneChannel {
    int handle;
    char *data;
    int len;
    int padc;
    int seq;
    int pad14;
};

struct sPhone {
    void *owner;
    char pad004[0x018 - 0x004];
    const char *sysName;
    const char *readName;
    struct PhoneChannel channels[8];
    int readPending;
    char pad0e4[0xc50 - 0x0e4];
    void *mutex;
    char padc54[0xc58 - 0xc54];
    void *respMgr;
    char padc5c[0xc64 - 0xc5c];
    void *codecMgr;
    struct GCFStruct *handsfreeReq;
    struct GCFStruct *powerReq;
    void *sysCallMgr;
    void *sendQueue;
    void *recvQueue;
    char padc7c[0xc88 - 0xc7c];
    int phoneType;
    char padc8c[0xc94 - 0xc8c];
    struct PSCFrame frame;
    char padea4[0xeb4 - 0xea4];
    int inFrame;
    int headerDone;
    int frameDone;
    char checksum;
    unsigned int length;
    unsigned int framePos;
    unsigned int dataPos;
    int isBTPC;
    char paded4[0xed8 - 0xed4];
    char lastSeq;
    const char *codec;
    char padee0[0xf48 - 0xee0];
    int nameOffset;
    char padf4c[0xf90 - 0xf4c];
    void *eventMgr;
    char padf94[0xfe4 - 0xf94];
    int resetFrame;
    char padfe8[0xff4 - 0xfe8];
    int powerState;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out,
                              unsigned int *outLen) __asm__("FUN_08047a34");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");
int EventMgr_Send(void *mgr, const char *name, const void *data, void *composeFunc) __asm__("FUN_080483b8");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int ResponseMgr_GetRespStruct(void *mgr, int seq, void **resp) __asm__("FUN_0813ef38");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
void sPhone_ResetPeikerFrame(struct sPhone *p) __asm__("FUN_081202f8");
int sPhone_SendGCFResp(struct sPhone *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_SendFinishUpdateResp(struct sPhone *p, void *gcf, const char *success, const char *result) __asm__("FUN_081214e4");
int sPhone_SendReadCall(void *handle) __asm__("FUN_08121b00");
int sPhone_AppendNadPower(void *gcf, struct sPhone *p) __asm__("FUN_08137720");
int sPhone_AppendDump(void *gcf, const char *dump) __asm__("FUN_081377a8");
int sPhone_ProcessNADPower(void *h, void *gcf) __asm__("FUN_0813c9e4");

extern const char ev_reset[] __asm__("s_083178f8");
extern const char id_success[] __asm__("s_0831866c");
extern const char id_result[] __asm__("s_08318674");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_parameterError[] __asm__("s_08319054");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char id_data[] __asm__("s_08319654");
extern const char ev_nadPower[] __asm__("s_0832199c");
extern const char name_registerEvents[] __asm__("s_08321f20");
extern const char name_getPhonePower[] __asm__("s_08322168");
extern const char res_systemError[] __asm__("s_083240a4");
extern const char id_error[] __asm__("s_08324eb0");
extern const char read_none[] __asm__("s_08326d98");
extern const char name_setPhonePower[] __asm__("s_083272bc");
extern const char name_setHandsfree[] __asm__("s_08327e5c");
extern const char name_startUpdate[] __asm__("s_0832cdd0");
extern const char name_finishUpdate[] __asm__("s_0832d134");
extern const char name_getVersion[] __asm__("s_0832d418");
extern const char name_transferData[] __asm__("s_0832dbd0");
extern const char name_getIODump[] __asm__("s_08332a80");
extern const char msg_eventSend[] __asm__("s_08332b4c");
extern const char msg_invalid[] __asm__("s_08332d4c");
extern const char msg_invalidType[] __asm__("s_08332d78");
extern const char msg_getData[] __asm__("s_08332dac");
extern const char msg_getError[] __asm__("s_08332dec");
extern const char read_phoneOff[] __asm__("s_08332e30");
extern const char msg_phoneOff[] __asm__("s_08332e48");
extern const char msg_handover[] __asm__("s_08332e74");
extern const char msg_ppInvalid[] __asm__("s_08332ea8");
extern const char msg_ppCalloc[] __asm__("s_08332ed4");
extern const char msg_ppDecode[] __asm__("s_08332f0c");
extern const char msg_calloc[] __asm__("s_08332f4c");
extern const char msg_sendMsg[] __asm__("s_08332f84");
extern const char msg_ppProcess[] __asm__("s_08332fbc");
extern const char msg_ppRead[] __asm__("s_08332ff8");
extern const char msg_parsePeiker[] __asm__("s_08333034");
extern const char msg_btInvalid[] __asm__("s_08333074");
extern const char msg_btCalloc[] __asm__("s_083330a0");
extern const char msg_btDecode[] __asm__("s_083330d8");
extern const char msg_pbCalloc[] __asm__("s_08333118");
extern const char msg_pbSendMsg[] __asm__("s_08333150");
extern const char msg_btProcess[] __asm__("s_08333188");
extern const char msg_btRead[] __asm__("s_083331c4");
extern const char msg_parseBTPC[] __asm__("s_083331fc");
extern const char msg_mutexWait[] __asm__("s_08333238");
extern const char msg_decode[] __asm__("s_08333274");
extern const char msg_mutexSignal[] __asm__("s_083332b4");
extern const char ctrl_ok[] __asm__("s_083332f4");
extern const char ctrl_timeout[] __asm__("s_08333304");
extern const char res_timeout[] __asm__("s_08333318");
extern const char msg_sendResp[] __asm__("s_08333330");
extern const char net_ok[] __asm__("s_08333368");
extern const char str_switchOff[] __asm__("s_08333380");
extern const char net_notAllowed[] __asm__("s_0833338c");
extern const char msg_getResult[] __asm__("s_083333ac");
extern const char msg_registerEvents[] __asm__("s_083333f0");
extern const char msg_nadPower[] __asm__("s_08333438");
extern const char msg_getString[] __asm__("s_08333474");
extern const char msg_getRespStruct[] __asm__("s_083334b0");
extern const char msg_respRemove[] __asm__("s_083334f0");
extern const char net_parameterError[] __asm__("s_08333528");
extern const char net_notOpen[] __asm__("s_0833354c");
extern const char msg_getSuccess[] __asm__("s_08333568");
extern const char update_ok[] __asm__("s_083335ac");
extern const char phone_updateOk[] __asm__("s_083335c0");
extern const char update_aborted[] __asm__("s_083335d0");
extern const char phone_updateAborted[] __asm__("s_083335e8");
extern const char phone_updateError[] __asm__("s_08333600");
extern const char id_getVersionError[] __asm__("s_08333614");
extern const char id_defVersionList[] __asm__("s_08333628");
extern const char id_needVersionList[] __asm__("s_0833363c");
extern const char msg_hwInvalid[] __asm__("s_08333650");
extern const char msg_hwListList[] __asm__("s_08333684");
extern const char msg_hwList[] __asm__("s_083336c0");
extern const char msg_hwFirst[] __asm__("s_083336f8");
extern const char msg_hwSecond[] __asm__("s_08333730");
extern const char str_idNad[] __asm__("s_08333768");
extern const char str_idNaw[] __asm__("s_08333770");
extern const char id_swVersion[] __asm__("s_08333778");
extern const char msg_hwAppend[] __asm__("s_08333784");
extern const char id_hwVersion[] __asm__("s_083337c8");
extern const char msg_hwSend[] __asm__("s_083337d4");

static __inline__ int sPhone_ProcessPSCFrame(void *const h)
{
    struct PSCFrame ack;
    struct sPhone *p;
    int ret = 0;
    struct PhoneMsg *ackMsg = 0;
    struct PhoneMsg *msg = 0;
    int repeated = 0;
    char checksum = 0;
    unsigned int type;
    unsigned int length;

    if (h == 0)
        ret = 1;
    else {
        p = h;
        ack.start = 0xaa;
        ack.version = 1;
        ack.seq = p->frame.seq;
        ack.lengthHigh = 0;
        ack.valid = 0;
        ack.lengthLow = 1;
        if (p->checksum == p->frame.checksum) {
            p->frame.valid = 1;
            ack.typeHigh = 4;
            ack.typeLow = 0;
        } else {
            p->frame.valid = 0;
            ack.typeHigh = 4;
            ack.typeLow = 1;
        }
        type = (p->frame.typeHigh << 8) + p->frame.typeLow;
        if (type != 0x400 && type != 0x401) {
            char seq = p->frame.seq;

            if (p->lastSeq == seq) {
                if (type != 0x180)
                    repeated = 1;
            }
            p->lastSeq = p->frame.seq;
            if (repeated == 0) {
                if ((ackMsg = internStarRec_PAL_calloc(1, sizeof(*ackMsg))) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_calloc);
                    ret = 1;
                } else if ((ackMsg->data = internStarRec_PAL_calloc(8, 1)) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_calloc);
                    ret = 1;
                } else {
                    ackMsg->len = 8;
                    checksum ^= ack.start;
                    checksum ^= ack.version;
                    checksum ^= ack.typeHigh;
                    checksum ^= ack.typeLow;
                    checksum ^= ack.seq;
                    checksum ^= ack.lengthHigh;
                    checksum ^= ack.lengthLow;
                    ackMsg->data[0] = ack.start;
                    ackMsg->data[1] = ack.version;
                    ackMsg->data[2] = ack.typeHigh;
                    ackMsg->data[3] = ack.typeLow;
                    ackMsg->data[4] = ack.seq;
                    ackMsg->data[5] = ack.lengthHigh;
                    ackMsg->data[6] = ack.lengthLow;
                    ackMsg->data[7] = checksum;
                    if (MsgQueue_SendMsg(p->sendQueue, ackMsg, 250) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_sendMsg);
                        ret = 1;
                    }
                }
            }
        }
        if (repeated == 0) {
            length = (p->frame.lengthHigh << 8) + p->frame.lengthLow;
            if ((msg = internStarRec_PAL_calloc(1, sizeof(*msg))) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_calloc);
                ret = 1;
            } else if ((msg->data = internStarRec_PAL_calloc(length + 7, 1)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_calloc);
                ret = 1;
            } else {
                msg->len = length + 7;
                if (length > 0 && length < 512)
                    StarRec_PAL_memcpy(msg->data + 7, p->frame.data, length);
                msg->data[0] = p->frame.start;
                msg->data[1] = p->frame.version;
                msg->data[2] = p->frame.typeHigh;
                msg->data[3] = p->frame.typeLow;
                msg->data[4] = p->frame.seq;
                msg->data[5] = p->frame.lengthHigh;
                msg->data[6] = p->frame.lengthLow;
                msg->data[length + 6] = p->frame.checksum;
                if (MsgQueue_SendMsg(p->recvQueue, msg, 256) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_sendMsg);
                    ret = 1;
                }
            }
        }
        if (ret != 0) {
            if (msg != 0) {
                if (msg->data != 0) {
                    internStarRec_PAL_free(msg->data);
                    msg->data = 0;
                }
                internStarRec_PAL_free(msg);
            }
            if (ackMsg != 0) {
                if (ackMsg->data != 0) {
                    internStarRec_PAL_free(ackMsg->data);
                    ackMsg->data = 0;
                }
                internStarRec_PAL_free(ackMsg);
            }
        }
    }
    return ret;
}

static __inline__ int sPhone_ParsePeikerFrame(void *h, const char *const str)
{
    struct sPhone *p;
    int ret = 0;
    char *buf = 0;
    unsigned int len = 0;
    unsigned int i;
    char c;

    if (h == 0)
        ret = 1;
    else if (p = h, str == 0) {
        CDispatcher_SendError2Router(p->owner, msg_ppInvalid);
        ret = 1;
    } else {
        if (StarRec_StrCodecMgrDecode(p->codecMgr, p->codec, str, StarRec_PAL_strlen(str), buf, &len) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_ppDecode);
            ret = 1;
        } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
            CDispatcher_SendError2Router(p->owner, msg_ppCalloc);
            ret = 1;
        } else if (StarRec_StrCodecMgrDecode(p->codecMgr, p->codec, str, StarRec_PAL_strlen(str), buf, &len) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_ppDecode);
            ret = 1;
        } else if (p->resetFrame != 0) {
            sPhone_ResetPeikerFrame(p);
            p->resetFrame = 0;
        } else {
            for (i = 0; i < len; i++) {
                c = buf[i];
                if (p->inFrame == 0 && c == (char)0xaa) {
                    p->inFrame = 1;
                    p->framePos = 0;
                }
                if (p->inFrame != 0) {
                    if (p->headerDone == 0) {
                        switch (p->framePos) {
                        case 0:
                            p->frame.start = c;
                            break;
                        case 1:
                            p->frame.version = c;
                            break;
                        case 2:
                            p->frame.typeHigh = c;
                            break;
                        case 3:
                            p->frame.typeLow = c;
                            break;
                        case 4:
                            p->frame.seq = c;
                            break;
                        case 5:
                            p->frame.lengthHigh = c;
                            break;
                        case 6:
                            p->frame.lengthLow = c;
                            p->headerDone = 1;
                            p->length = (p->frame.lengthHigh << 8) + p->frame.lengthLow;
                            break;
                        }
                        p->checksum ^= c;
                    } else if (p->frameDone == 0) {
                        unsigned int last = p->length;

                        last -= 1;
                        if (p->length == 0)
                            p->frameDone = 1;
                        else if (p->length < 512) {
                            if (p->dataPos >= last) {
                                p->frame.checksum = c;
                                p->frameDone = 1;
                                if (sPhone_ProcessPSCFrame(p) != 0) {
                                    CDispatcher_SendError2Router(p->owner, msg_ppProcess);
                                    ret = 1;
                                }
                                sPhone_ResetPeikerFrame(p);
                            } else {
                                p->frame.data[p->dataPos] = c;
                                p->checksum ^= c;
                                p->dataPos++;
                            }
                        } else
                            sPhone_ResetPeikerFrame(p);
                    }
                    p->framePos++;
                }
            }
            internStarRec_PAL_free(buf);
            buf = 0;
        }
        if (p->readPending == 0) {
            if (sPhone_SendReadCall(p) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ppRead);
                ret = 1;
            }
        }
        if (ret != 0) {
            if (buf != 0)
                internStarRec_PAL_free(buf);
        }
    }
    return ret;
}

static __inline__ int sPhone_ProcessBTPCFrame(struct sPhone *const p)
{
    int ret = 0;
    struct PhoneMsg *msg;
    unsigned int length;
    char *frame;

    if (p == 0)
        ret = 1;
    else {
        frame = &p->frame.start;
        length = (unsigned char)frame[1];
        if ((msg = internStarRec_PAL_calloc(1, sizeof(*msg))) == 0) {
            CDispatcher_SendError2Router(p->owner, msg_pbCalloc);
            ret = 1;
        } else if ((msg->data = internStarRec_PAL_calloc(length + 3, 1)) == 0) {
            CDispatcher_SendError2Router(p->owner, msg_pbCalloc);
            ret = 1;
        } else {
            msg->len = length + 3;
            if (length > 0 && length < 512)
                StarRec_PAL_memcpy(msg->data + 3, frame + 3, length);
            msg->data[0] = frame[0];
            msg->data[1] = frame[1];
            msg->data[2] = frame[2];
            if (MsgQueue_SendMsg(p->recvQueue, msg, 256) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_pbSendMsg);
                ret = 1;
            }
        }
        if (ret != 0) {
            if (msg != 0) {
                if (msg->data != 0) {
                    internStarRec_PAL_free(msg->data);
                    msg->data = 0;
                }
                internStarRec_PAL_free(msg);
            }
        }
    }
    return ret;
}

static __inline__ int sPhone_ParseBTPCFrame(void *h, const char *const str)
{
    struct sPhone *p;
    int ret = 0;
    char *buf = 0;
    unsigned int len = 0;
    char *frame;
    unsigned int i;
    char c;

    if (h == 0)
        ret = 1;
    else if (p = h, frame = &p->frame.start, str == 0) {
        CDispatcher_SendError2Router(p->owner, msg_btInvalid);
        ret = 1;
    } else {
        if (StarRec_StrCodecMgrDecode(p->codecMgr, p->codec, str, StarRec_PAL_strlen(str), buf, &len) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_btDecode);
            ret = 1;
        } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
            CDispatcher_SendError2Router(p->owner, msg_btCalloc);
            ret = 1;
        } else if (StarRec_StrCodecMgrDecode(p->codecMgr, p->codec, str, StarRec_PAL_strlen(str), buf, &len) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_btDecode);
            ret = 1;
        } else {
            len++;
            for (i = 0; i < len; i++) {
                c = buf[i];
                if (p->inFrame == 0 && c == (char)0xaa) {
                    p->inFrame = 1;
                    p->framePos = 0;
                }
                if (p->inFrame != 0) {
                    if (p->headerDone == 0) {
                        switch (p->framePos) {
                        case 0:
                            frame[0] = c;
                            break;
                        case 1:
                            frame[1] = c;
                            break;
                        case 2:
                            frame[2] = c;
                            p->frame.lengthLow = c;
                            p->headerDone = 1;
                            p->length = (unsigned char)frame[1];
                            break;
                        }
                    } else if (p->frameDone == 0) {
                        unsigned int last = p->length;

                        last -= 2;
                        if (p->length > 0 && p->length < 512) {
                            if (p->dataPos >= last) {
                                p->frameDone = 1;
                                if (sPhone_ProcessBTPCFrame(p) != 0) {
                                    CDispatcher_SendError2Router(p->owner, msg_btProcess);
                                    ret = 1;
                                }
                                sPhone_ResetPeikerFrame(p);
                            } else {
                                frame[p->dataPos + 3] = c;
                                p->dataPos++;
                            }
                        } else
                            sPhone_ResetPeikerFrame(p);
                    }
                    p->framePos++;
                }
            }
            sPhone_ResetPeikerFrame(p);
            internStarRec_PAL_free(buf);
            buf = 0;
        }
        if (p->readPending == 0) {
            if (sPhone_SendReadCall(p) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_btRead);
                ret = 1;
            }
        }
        if (ret != 0) {
            if (buf != 0)
                internStarRec_PAL_free(buf);
        }
    }
    return ret;
}

static __inline__ int sPhone_SendGetHWVersionResp(struct sPhone *p, void *const gcf, const char *const result,
                                                  struct GcfNode *const def, struct GcfNode *const need)
{
    int ret = 0;
    const char *swVersion = 0;
    const char *hwVersion = 0;
    struct GcfNode *entry;
    struct GcfNode *first;
    struct GcfNode *second;

    if (p == 0)
        ret = 1;
    else if (gcf == 0 || def == 0 || need == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_hwInvalid);
        ret = 1;
    } else if (def->type != 5 || need->type != 5) {
        CDispatcher_SendError2Router(p->owner, msg_hwListList);
        ret = 1;
    } else {
        for (entry = def->value.list; entry != 0; entry = entry->next) {
            if (entry->type != 5) {
                CDispatcher_SendError2Router(p->owner, msg_hwList);
                ret = 1;
            } else if ((first = entry->value.list) == 0 || first->type != 2) {
                CDispatcher_SendError2Router(p->owner, msg_hwFirst);
                ret = 1;
            } else if ((second = first->next) == 0 || second->type != 2) {
                CDispatcher_SendError2Router(p->owner, msg_hwSecond);
                ret = 1;
            } else if (StarRec_PAL_strcmp(first->value.str, str_idNad) == 0)
                swVersion = second->value.str;
            else if (StarRec_PAL_strcmp(first->value.str, str_idNaw) == 0)
                hwVersion = second->value.str;
        }
        if (GCFStruct_AppendStringFV(gcf, id_swVersion, swVersion) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_hwAppend);
            ret = 1;
        }
        if (GCFStruct_AppendStringFV(gcf, id_hwVersion, hwVersion) != 0
            || GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_hwAppend);
            ret = 1;
        } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_hwSend);
            ret = 1;
        }
    }
    return ret;
}

int sPhone_ResponseCallback(void *h, struct GCFStruct *gcf) __asm__("FUN_0813ce14");

int sPhone_ResponseCallback(void *h, struct GCFStruct *gcf)
{
    int err = 0;
    const char *ident = 0;
    const char *data = 0;
    unsigned int len = 0;
    void *resp = 0;
    const char *success = 0;
    const char *dump = 0;
    struct GcfNode *def = 0;
    struct GcfNode *need = 0;
    struct sPhone *p;
    const char *result;
    const char *update;
    int channel;
    int i;
    int r;

    if (h == 0)
        err = 1;
    else if (p = h, gcf == 0) {
        CDispatcher_SendError2Router(p->owner, msg_invalid);
        err = 1;
    } else if (gcf->type != 2) {
        CDispatcher_SendError2Router(p->owner, msg_invalidType);
        err = 1;
    } else if (p->sysName != 0 && StarRec_PAL_strcmp(p->sysName, gcf->src->name) == 0) {
        switch (SysCallMgr_RecvResp(p->sysCallMgr, gcf)) {
        case 0:
        case 3:
            break;
        default:
            err = 1;
            break;
        }
    } else if (p->readName != 0 && StarRec_PAL_strcmp(p->readName, gcf->src->name) == 0) {
        if (GCFStruct_GetString(gcf, id_data, &data) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getData);
            err = 1;
        } else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getError);
            err = 1;
        } else if (StarRec_PAL_strcmp(ident, read_none) != 0) {
            if (StarRec_PAL_strcmp(ident, read_phoneOff) == 0)
                CDispatcher_SendInfo2Router(p->owner, msg_phoneOff);
            else {
                CDispatcher_SendError2Router(p->owner, msg_handover);
                err = 1;
            }
        } else if (p->phoneType == 3 && p->isBTPC == 0) {
            if (sPhone_ParsePeikerFrame(p, data) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_parsePeiker);
                err = 1;
            }
        } else if (p->isBTPC != 0) {
            if (sPhone_ParseBTPCFrame(p, data) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_parseBTPC);
                err = 1;
            }
        } else {
            channel = 0;
            for (i = 0; i < 8; i++)
                if (p->channels[i].seq == gcf->seq)
                    channel = i;
            if (StarRec_PAL_MutexWait(p->mutex) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_mutexWait);
                err = 1;
            } else if (StarRec_StrCodecMgrDecode(p->codecMgr, p->codec, data, StarRec_PAL_strlen(data), 0, &len) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_decode);
                err = 1;
            } else if ((p->channels[channel].data = internStarRec_PAL_calloc(len, 1)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_calloc);
                err = 1;
            } else if (StarRec_StrCodecMgrDecode(p->codecMgr, p->codec, data, StarRec_PAL_strlen(data),
                                                 p->channels[channel].data, &len) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_decode);
                err = 1;
            } else {
                p->channels[channel].len = len;
                if (StarRec_PAL_MutexSignal(p->mutex) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_mutexSignal);
                    err = 1;
                }
            }
        }
    } else if (StarRec_PAL_strcmp(name_setHandsfree, gcf->src->name) == 0) {
        if (p->handsfreeReq != 0) {
            if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_getError);
                err = 1;
            } else {
                if (StarRec_PAL_strcmp(ident, ctrl_ok) == 0)
                    result = res_ok;
                else if (StarRec_PAL_strcmp(ident, ctrl_timeout) == 0)
                    result = res_timeout;
                else
                    result = res_systemError;
                if (sPhone_SendGCFResp(p, p->handsfreeReq, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_sendResp);
                    err = 1;
                }
            }
            if (err != 0)
                GCFStruct_FreeGCFStruct(p->handsfreeReq);
            p->handsfreeReq = 0;
        }
    } else if (StarRec_PAL_strcmp(name_setPhonePower, gcf->src->name + p->nameOffset) == 0) {
        if (p->powerReq != 0) {
            if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_getError);
                err = 1;
            } else {
                if (StarRec_PAL_strcmp(ident, net_ok) == 0) {
                    result = res_ok;
                    if (StarRec_PAL_strstr(p->powerReq->src->name, str_switchOff) != 0)
                        p->powerState = 3;
                } else if (StarRec_PAL_strcmp(ident, net_notAllowed) == 0)
                    result = res_notAllowed;
                else
                    result = res_systemError;
                if (sPhone_SendGCFResp(p, p->powerReq, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_sendResp);
                    err = 1;
                }
            }
            if (err != 0)
                GCFStruct_FreeGCFStruct(p->powerReq);
            p->powerReq = 0;
        }
    } else if (StarRec_PAL_strcmp(name_registerEvents, gcf->src->name) == 0) {
        if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getResult);
            err = 1;
        } else if (StarRec_PAL_strcmp(net_ok, ident) != 0)
            CDispatcher_SendError2Router(p->owner, msg_registerEvents);
    } else if (StarRec_PAL_strcmp(name_getPhonePower, gcf->src->name) == 0) {
        if (sPhone_ProcessNADPower(p, gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_nadPower);
            err = 1;
        }
    } else if (StarRec_PAL_strcmp(name_getIODump, gcf->src->name) == 0) {
        if (GCFStruct_GetString(gcf, id_data, &dump) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getString);
            err = 1;
        } else {
            r = EventMgr_Send(p->eventMgr, ev_reset, dump, sPhone_AppendDump);
            if (r != 0 && r != 3) {
                CDispatcher_SendError2Router(p->owner, msg_eventSend);
                err = 1;
            }
        }
        r = EventMgr_Send(p->eventMgr, ev_nadPower, p, sPhone_AppendNadPower);
        if (r != 0 && r != 3) {
            CDispatcher_SendError2Router(p->owner, msg_eventSend);
            err = 1;
        }
    } else if (StarRec_PAL_strcmp(name_startUpdate, gcf->src->name + p->nameOffset) == 0
               || StarRec_PAL_strcmp(name_transferData, gcf->src->name + p->nameOffset) == 0) {
        if (ResponseMgr_GetRespStruct(p->respMgr, gcf->seq, &resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getRespStruct);
            err = 1;
        } else if (ResponseMgr_Remove(p->respMgr, resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_respRemove);
            err = 1;
        } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getResult);
            err = 1;
        } else {
            if (StarRec_PAL_strcmp(ident, net_ok) == 0)
                result = res_ok;
            else if (StarRec_PAL_strcmp(ident, net_notAllowed) == 0)
                result = res_notAllowed;
            else if (StarRec_PAL_strcmp(ident, net_parameterError) == 0)
                result = res_parameterError;
            else if (StarRec_PAL_strcmp(ident, net_notOpen) == 0)
                result = res_notOpen;
            else
                result = res_systemError;
            if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sendResp);
                err = 1;
            }
        }
        if (err != 0 && resp != 0) {
            internStarRec_PAL_free(resp);
            resp = 0;
        }
    } else if (StarRec_PAL_strcmp(name_finishUpdate, gcf->src->name + p->nameOffset) == 0) {
        if (ResponseMgr_GetRespStruct(p->respMgr, gcf->seq, &resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getRespStruct);
            err = 1;
        } else if (ResponseMgr_Remove(p->respMgr, resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_respRemove);
            err = 1;
        } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getResult);
            err = 1;
        } else if (GCFStruct_GetIdentifier(gcf, id_success, &success) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getSuccess);
            err = 1;
        } else {
            if (StarRec_PAL_strcmp(success, update_ok) == 0)
                update = phone_updateOk;
            else if (StarRec_PAL_strcmp(success, update_aborted) == 0)
                update = phone_updateAborted;
            else
                update = phone_updateError;
            if (StarRec_PAL_strcmp(ident, net_ok) == 0)
                result = res_ok;
            else if (StarRec_PAL_strcmp(ident, net_notAllowed) == 0)
                result = res_notAllowed;
            else if (StarRec_PAL_strcmp(ident, net_parameterError) == 0)
                result = res_parameterError;
            else if (StarRec_PAL_strcmp(ident, net_notOpen) == 0)
                result = res_notOpen;
            else
                result = res_systemError;
            if (sPhone_SendFinishUpdateResp(p, resp, update, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sendResp);
                err = 1;
            }
        }
    } else if (StarRec_PAL_strcmp(name_getVersion, gcf->src->name + p->nameOffset) == 0) {
        if (ResponseMgr_GetRespStruct(p->respMgr, gcf->seq, &resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getRespStruct);
            err = 1;
        } else if (ResponseMgr_Remove(p->respMgr, resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_respRemove);
            err = 1;
        } else if (GCFStruct_GetIdentifier(gcf, id_getVersionError, &ident) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getResult);
            err = 1;
        } else if (GCFStruct_GetNextFV4Name(gcf->fields, id_defVersionList, &def) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getSuccess);
            err = 1;
        } else if (GCFStruct_GetNextFV4Name(gcf->fields, id_needVersionList, &need) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_getSuccess);
            err = 1;
        } else {
            if (StarRec_PAL_strcmp(ident, net_ok) == 0)
                result = res_ok;
            else if (StarRec_PAL_strcmp(ident, net_notAllowed) == 0)
                result = res_notAllowed;
            else if (StarRec_PAL_strcmp(ident, net_parameterError) == 0)
                result = res_parameterError;
            else if (StarRec_PAL_strcmp(ident, net_notOpen) == 0)
                result = res_notOpen;
            else
                result = res_systemError;
            if (sPhone_SendGetHWVersionResp(p, resp, result, def, need) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sendResp);
                err = 1;
            }
        }
        if (err != 0 && resp != 0) {
            internStarRec_PAL_free(resp);
            resp = 0;
        }
    }
    return err;
}
