/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x1c - 0x0c];
    char router[0xc4 - 0x1c];
    char prefix[1];
};

struct SMSEntry {
    char name[64];
    int status;
    char pdu[400];
};

struct SMSDetailReq {
    int index;
    long storage;
};

struct SMSDetailResp {
    struct SMSEntry *entry;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sSMS_PhoneSMSPeekDetail_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08095844");
int sSMS_PhoneSMSPeekDetail_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080958b8");

extern const char d_082aa541[] __asm__("d_082aa541");
extern const char msg_badEntry[] __asm__("s_082aafb8");
extern const char msg_badResult[] __asm__("s_082aaff8");
extern const char str_sysCall[] __asm__("s_082ab03c");
extern const char msg_tooLong[] __asm__("s_082ab050");
extern const char msg_initFailed[] __asm__("s_082ab0a8");
extern const char msg_timeout[] __asm__("s_082ab100");
extern const char msg_sendFailed[] __asm__("s_082ab134");

int SMS_PhoneSMSPeekDetail_Call(struct SMS *m, int index, int storage, struct SMSEntry *pSMSEntry, int *pPhoneResult) __asm__("FUN_080956cc");

static __inline__ void sInitResp(struct SMSDetailResp *r, struct SMSEntry *e)
{
    r->entry = e;
    r->result = 0;
    r->entry->name[0] = 0;
    r->entry->pdu[0] = 0;
    r->entry->status = 0;
}

int SMS_PhoneSMSPeekDetail_Call(struct SMS *m, int index, int storage, struct SMSEntry *const pSMSEntry, int *const pPhoneResult)
{
    struct SysCallResp sc = {0};
    char name[64];
    struct SMSDetailReq req;
    struct SMSDetailResp resp;
    int ret = 0;

    name[0] = d_082aa541[3];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (pSMSEntry == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badEntry);
    } else if (pPhoneResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        req.index = index;
        req.storage = storage;
        sInitResp(&resp, pSMSEntry);
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req,
                                               sSMS_PhoneSMSPeekDetail_callDataComposeFunc, &resp,
                                               sSMS_PhoneSMSPeekDetail_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 30);
                switch (ret) {
                case 0:
                    *pPhoneResult = resp.result;
                    break;
                case 4:
                    CDispatcher_SendError2Router(m->owner, msg_timeout);
                    break;
                default:
                    CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
