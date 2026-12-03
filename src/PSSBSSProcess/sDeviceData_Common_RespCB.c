/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x08 - 0x04];
    void *sysCallMgr;
    char pad0c[0x34 - 0x0c];
    char phonePrefix[0x8c - 0x34];
    unsigned int flags;
    char pad90[0xec - 0x90];
    int msgQueue;
    char padf0[0x5f0 - 0xf0];
    char daPrefix[1];
};

struct DD_CallInfo {
    const char *name;
};

struct DD_Resp {
    int type;
    int pad04;
    int pad08;
    struct DD_CallInfo *call;
};

struct DD_msg {
    long type;
    int result;
    char pad8[0xd4 - 8];
};

extern const char msg_noResp[] __asm__("s_0829e8a0");
extern const char str_downloadPhonebook[] __asm__("s_0829e03c");
extern const char msg_pdBadType[] __asm__("s_0829e8e0");
extern const char msg_pdIgnored[] __asm__("s_0829e924");
extern const char id_result[] __asm__("s_0829bd9c");
extern const char msg_pdGetIdent[] __asm__("s_0829e980");
extern const char msg_pdResultId[] __asm__("s_0829e9e8");
extern const char msg_pdMalloc[] __asm__("s_0829ea48");
extern const char msg_pdSend[] __asm__("s_0829eaa0");
extern const char str_readPhoneBook[] __asm__("s_0829e674");
extern const char msg_rpBadType[] __asm__("s_0829eb18");
extern const char msg_rpIgnored[] __asm__("s_0829eb54");
extern const char msg_rpGetIdent[] __asm__("s_0829eba8");
extern const char msg_rpResultId[] __asm__("s_0829ec08");
extern const char msg_rpMalloc[] __asm__("s_0829ec60");
extern const char msg_rpSend[] __asm__("s_0829ecb4");
extern const char str_synchronize[] __asm__("s_0829ed24");
extern const char msg_syBadType[] __asm__("s_0829ed34");
extern const char msg_syIgnored[] __asm__("s_0829ed70");
extern const char msg_syGetIdent[] __asm__("s_0829edc4");
extern const char msg_syResultId[] __asm__("s_0829ee20");
extern const char msg_syMalloc[] __asm__("s_0829ee74");
extern const char msg_sySend[] __asm__("s_0829eec4");
extern const char msg_recvResp[] __asm__("s_0829ef38");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08089b8c");
int DaResult_fromStr(const char *s, int *out) __asm__("FUN_08089c88");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int MsgQueue_TrySendMsg(int q, void *msg, int prio) __asm__("FUN_08048c78");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");

int sDeviceData_Common_RespCB(struct DD *dd, struct DD_Resp *resp) __asm__("FUN_0808bc7c");

static inline int sDeviceData_PhoneDownloadPhonebook_RespCB(struct DD *const dd, struct DD_Resp *const resp)
{
    int ret = 0;
    const char *result = 0;
    int id = 5;
    struct DD_msg *m;

    if (resp->type != 2) {
        ret = 1;
        CDispatcher_SendError2Router(dd->owner, msg_pdBadType);
    } else if (!(dd->flags & 1))
        CDispatcher_SendError2Router(dd->owner, msg_pdIgnored);
    else if (GCFStruct_GetIdentifier(resp, id_result, &result) != 0)
        CDispatcher_SendError2Router(dd->owner, msg_pdGetIdent);
    else if (PhoneResult_fromStr(result, &id) != 0)
        CDispatcher_SendError2Router(dd->owner, msg_pdResultId);
    else if ((m = internStarRec_PAL_malloc(sizeof(*m))) == 0)
        CDispatcher_SendError2Router(dd->owner, msg_pdMalloc);
    else {
        StarRec_PAL_memset(m, 0, sizeof(*m));
        m->type = 1;
        m->result = id;
        if (MsgQueue_TrySendMsg(dd->msgQueue, m, 0) != 0) {
            internStarRec_PAL_free(m);
            CDispatcher_SendError2Router(dd->owner, msg_pdSend);
        }
    }
    return ret;
}

static inline int sDeviceData_DAReadPhoneBook_RespCB(struct DD *dd, struct DD_Resp *const resp)
{
    int ret = 0;
    const char *result = 0;
    int id = 4;
    struct DD_msg *m;

    if (resp->type != 2) {
        ret = 1;
        CDispatcher_SendError2Router(dd->owner, msg_rpBadType);
    } else if (!(dd->flags & 1))
        CDispatcher_SendError2Router(dd->owner, msg_rpIgnored);
    else if (GCFStruct_GetIdentifier(resp, id_result, &result) != 0)
        CDispatcher_SendError2Router(dd->owner, msg_rpGetIdent);
    else if (DaResult_fromStr(result, &id) != 0)
        CDispatcher_SendError2Router(dd->owner, msg_rpResultId);
    else if ((m = internStarRec_PAL_malloc(sizeof(*m))) == 0)
        CDispatcher_SendError2Router(dd->owner, msg_rpMalloc);
    else {
        StarRec_PAL_memset(m, 0, sizeof(*m));
        m->type = 1;
        switch (id) {
        case 1:
            m->result = 1;
            break;
        case 2:
            m->result = 2;
            break;
        case 6:
            m->result = 6;
            break;
        case 3:
        case 8:
            m->result = 3;
            break;
        default:
            m->result = 5;
            break;
        }
        if (MsgQueue_TrySendMsg(dd->msgQueue, m, 0) != 0) {
            internStarRec_PAL_free(m);
            CDispatcher_SendError2Router(dd->owner, msg_rpSend);
        }
    }
    return ret;
}

static inline int sDeviceData_DASynchronize_RespCB(struct DD *dd, struct DD_Resp *const resp)
{
    int ret = 0;
    const char *result = 0;
    int id = 4;
    struct DD_msg *m;

    if (resp->type != 2) {
        ret = 1;
        CDispatcher_SendError2Router(dd->owner, msg_syBadType);
    } else if (!(dd->flags & 1))
        CDispatcher_SendError2Router(dd->owner, msg_syIgnored);
    else if (GCFStruct_GetIdentifier(resp, id_result, &result) != 0)
        CDispatcher_SendError2Router(dd->owner, msg_syGetIdent);
    else if (DaResult_fromStr(result, &id) != 0)
        CDispatcher_SendError2Router(dd->owner, msg_syResultId);
    else if ((m = internStarRec_PAL_calloc(1, sizeof(*m))) == 0)
        CDispatcher_SendError2Router(dd->owner, msg_syMalloc);
    else {
        m->type = 5;
        switch (id) {
        case 1:
            m->result = 1;
            break;
        case 2:
            m->result = 2;
            break;
        case 6:
            m->result = 6;
            break;
        case 3:
        case 8:
            m->result = 3;
            break;
        default:
            m->result = 5;
            break;
        }
        if (MsgQueue_TrySendMsg(dd->msgQueue, m, 0) != 0) {
            internStarRec_PAL_free(m);
            CDispatcher_SendError2Router(dd->owner, msg_sySend);
        }
    }
    return ret;
}

int sDeviceData_Common_RespCB(struct DD *const dd, struct DD_Resp *const resp)
{
    int ret = 0;
    int handled = 0;
    int r;

    if (dd == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(dd->owner, msg_noResp);
    } else {
        if (StarRec_PAL_strncmp(resp->call->name, dd->phonePrefix, StarRec_PAL_strlen(dd->phonePrefix)) == 0) {
            if (StarRec_PAL_strcmp(resp->call->name + StarRec_PAL_strlen(dd->phonePrefix), str_downloadPhonebook) == 0) {
                ret = sDeviceData_PhoneDownloadPhonebook_RespCB(dd, resp);
                handled = 1;
            }
        } else if (StarRec_PAL_strncmp(resp->call->name, dd->daPrefix, StarRec_PAL_strlen(dd->daPrefix)) == 0) {
            if (StarRec_PAL_strcmp(resp->call->name + StarRec_PAL_strlen(dd->daPrefix), str_readPhoneBook) == 0) {
                ret = sDeviceData_DAReadPhoneBook_RespCB(dd, resp);
                handled = 1;
            } else if (StarRec_PAL_strcmp(resp->call->name + StarRec_PAL_strlen(dd->daPrefix), str_synchronize) == 0) {
                ret = sDeviceData_DASynchronize_RespCB(dd, resp);
                handled = 1;
            }
        } else
            handled = 0;
        if (handled == 0) {
            if ((r = SysCallMgr_RecvResp(dd->sysCallMgr, resp)) != 0 && r != 3) {
                ret = 1;
                CDispatcher_SendError2Router(dd->owner, msg_recvResp);
            }
        }
    }
    return ret;
}
