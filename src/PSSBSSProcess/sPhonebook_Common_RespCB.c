/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad04[0x08 - 0x04];
    void *sysCallMgr;
    char pad0c[0x60 - 0x0c];
    char daPrefix[0xd0 - 0x60];
    unsigned int flags;
    char padd4[0x2b8 - 0xd4];
    char phonePrefix[0x380 - 0x2b8];
    int msgQueue;
};

struct PB_CallInfo {
    const char *name;
};

struct PB_Resp {
    int type;
    int pad04;
    int pad08;
    struct PB_CallInfo *call;
};

struct Phonebook_msg {
    long type;
    int result;
    char pad8[0x254 - 8];
};

extern const char msg_noResp[] __asm__("s_0825e51c");
extern const char str_downloadPhonebook[] __asm__("s_0825dd34");
extern const char msg_pdBadType[] __asm__("s_0825e55c");
extern const char msg_pdIgnored[] __asm__("s_0825e5a0");
extern const char id_result[] __asm__("s_0825a4b4");
extern const char msg_pdGetIdent[] __asm__("s_0825e5fc");
extern const char msg_pdResultId[] __asm__("s_0825e654");
extern const char msg_pdMalloc[] __asm__("s_0825e6a8");
extern const char msg_pdSend[] __asm__("s_0825e6f4");
extern const char str_readPhoneBook[] __asm__("s_0825e310");
extern const char msg_rpBadType[] __asm__("s_0825e74c");
extern const char msg_rpIgnored[] __asm__("s_0825e788");
extern const char msg_rpGetIdent[] __asm__("s_0825e7dc");
extern const char msg_rpResultId[] __asm__("s_0825e82c");
extern const char msg_rpMalloc[] __asm__("s_0825e878");
extern const char msg_rpSend[] __asm__("s_0825e8bc");
extern const char str_synchronize[] __asm__("s_0825e910");
extern const char msg_syBadType[] __asm__("s_0825e920");
extern const char msg_syIgnored[] __asm__("s_0825e95c");
extern const char msg_syGetIdent[] __asm__("s_0825e9b0");
extern const char msg_syResultId[] __asm__("s_0825ea00");
extern const char msg_sySend[] __asm__("s_0825ea48");
extern const char msg_recvResp[] __asm__("s_0825ea98");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_0805c538");
int DaResult_fromStr(const char *s, int *out) __asm__("FUN_0805c634");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int MsgQueue_TrySendMsg(int q, void *msg, int prio) __asm__("FUN_08048c78");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");

int sPhonebook_Common_RespCB(struct Phonebook *pb, struct PB_Resp *resp) __asm__("FUN_0805ecf0");

static inline int sPhonebook_PhoneDownloadPhonebook_RespCB(struct Phonebook *const pb, struct PB_Resp *const resp)
{
    int ret = 1;
    const char *result = 0;
    int id = 5;
    struct Phonebook_msg *m;

    if (resp->type != 2)
        CDispatcher_SendError2Router(pb->owner, msg_pdBadType);
    else if (!(pb->flags & 1))
        CDispatcher_SendError2Router(pb->owner, msg_pdIgnored);
    else if (GCFStruct_GetIdentifier(resp, id_result, &result) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_pdGetIdent);
    else if (PhoneResult_fromStr(result, &id) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_pdResultId);
    else if ((m = internStarRec_PAL_malloc(sizeof(*m))) == 0)
        CDispatcher_SendError2Router(pb->owner, msg_pdMalloc);
    else {
        StarRec_PAL_memset(m, 0, sizeof(*m));
        m->result = id;
        m->type = 1;
        if (MsgQueue_TrySendMsg(pb->msgQueue, m, 0) != 0) {
            internStarRec_PAL_free(m);
            CDispatcher_SendError2Router(pb->owner, msg_pdSend);
        } else
            ret = 0;
    }
    return ret;
}

static inline int sPhonebook_DAReadPhoneBook_RespCB(struct Phonebook *pb, struct PB_Resp *const resp)
{
    int ret = 1;
    const char *result = 0;
    int id = 4;
    struct Phonebook_msg *m;

    if (resp->type != 2)
        CDispatcher_SendError2Router(pb->owner, msg_rpBadType);
    else if (!(pb->flags & 1))
        CDispatcher_SendError2Router(pb->owner, msg_rpIgnored);
    else if (GCFStruct_GetIdentifier(resp, id_result, &result) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_rpGetIdent);
    else if (DaResult_fromStr(result, &id) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_rpResultId);
    else if ((m = internStarRec_PAL_malloc(sizeof(*m))) == 0)
        CDispatcher_SendError2Router(pb->owner, msg_rpMalloc);
    else {
        StarRec_PAL_memset(m, 0, sizeof(*m));
        m->type = ret;
        switch (id) {
        case 1:
            m->result = 1;
            break;
        case 3:
            m->result = 3;
            break;
        case 2:
            m->result = 2;
            break;
        case 6:
            m->result = 6;
            break;
        default:
            m->result = 5;
            break;
        }
        if (MsgQueue_TrySendMsg(pb->msgQueue, m, 0) != 0) {
            internStarRec_PAL_free(m);
            CDispatcher_SendError2Router(pb->owner, msg_rpSend);
        } else
            ret = 0;
    }
    return ret;
}

static inline int sPhonebook_DASynchronize_RespCB(struct Phonebook *pb, struct PB_Resp *const resp)
{
    int ret = 1;
    const char *result = 0;
    int id = 4;
    struct Phonebook_msg *m;

    if (resp->type != 2)
        CDispatcher_SendError2Router(pb->owner, msg_syBadType);
    else if (!(pb->flags & 1))
        CDispatcher_SendError2Router(pb->owner, msg_syIgnored);
    else if (GCFStruct_GetIdentifier(resp, id_result, &result) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_syGetIdent);
    else if (DaResult_fromStr(result, &id) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_syResultId);
    else if ((m = internStarRec_PAL_malloc(sizeof(*m))) == 0)
        CDispatcher_SendError2Router(pb->owner, msg_rpMalloc);
    else {
        StarRec_PAL_memset(m, 0, sizeof(*m));
        m->type = ret;
        switch (id) {
        case 1:
            m->result = 1;
            break;
        case 3:
            m->result = 3;
            break;
        case 2:
            m->result = 2;
            break;
        case 6:
            m->result = 6;
            break;
        default:
            m->result = 5;
            break;
        }
        if (MsgQueue_TrySendMsg(pb->msgQueue, m, 0) != 0) {
            internStarRec_PAL_free(m);
            CDispatcher_SendError2Router(pb->owner, msg_sySend);
        } else
            ret = 0;
    }
    return ret;
}

int sPhonebook_Common_RespCB(struct Phonebook *const pb, struct PB_Resp *const resp)
{
    int ret = 0;
    int handled = 0;
    int r;

    if (pb == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pb->owner, msg_noResp);
    } else {
        if (StarRec_PAL_strncmp(resp->call->name, pb->phonePrefix, StarRec_PAL_strlen(pb->phonePrefix)) == 0) {
            if (StarRec_PAL_strcmp(resp->call->name + StarRec_PAL_strlen(pb->phonePrefix), str_downloadPhonebook) == 0) {
                ret = sPhonebook_PhoneDownloadPhonebook_RespCB(pb, resp);
                handled = 1;
            }
        } else if (StarRec_PAL_strncmp(resp->call->name, pb->daPrefix, StarRec_PAL_strlen(pb->daPrefix)) == 0) {
            if (StarRec_PAL_strcmp(resp->call->name + StarRec_PAL_strlen(pb->daPrefix), str_readPhoneBook) == 0) {
                ret = sPhonebook_DAReadPhoneBook_RespCB(pb, resp);
                handled = 1;
            } else if (StarRec_PAL_strcmp(resp->call->name + StarRec_PAL_strlen(pb->daPrefix), str_synchronize) == 0) {
                ret = sPhonebook_DASynchronize_RespCB(pb, resp);
                handled = 1;
            }
        } else
            handled = 0;
        if (handled == 0) {
            if ((r = SysCallMgr_RecvResp(pb->sysCallMgr, resp)) != 0 && r != 3) {
                ret = 1;
                CDispatcher_SendError2Router(pb->owner, msg_recvResp);
            }
        }
    }
    return ret;
}
