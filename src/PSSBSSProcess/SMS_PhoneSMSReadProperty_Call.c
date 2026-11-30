/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x1c - 0x0c];
    char router[0xc4 - 0x1c];
    char prefix[1];
};

struct SMS_readPropertyReq {
    long storage;
};

struct SMS_readPropertyResp {
    void *owner;
    int *used;
    int *total;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sSMS_PhoneSMSReadProperty_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08095578");
int sSMS_PhoneSMSReadProperty_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080955d0");

extern const char d_082aa541[] __asm__("d_082aa541");
extern const char msg_badUsed[] __asm__("s_082aabbc");
extern const char msg_badTotal[] __asm__("s_082aabf8");
extern const char msg_badResult[] __asm__("s_082aac38");
extern const char str_sysCall[] __asm__("s_082aac7c");
extern const char msg_tooLong[] __asm__("s_082aac90");
extern const char msg_initFailed[] __asm__("s_082aacec");
extern const char msg_timeout[] __asm__("s_082aad44");
extern const char msg_sendFailed[] __asm__("s_082aad7c");

int SMS_PhoneSMSReadProperty_Call(struct SMS *m, int storage, int *pUsed, int *pTotal, int *pPhoneResult) __asm__("FUN_080953d0");

int SMS_PhoneSMSReadProperty_Call(struct SMS *m, int storage, int *pUsed, int *pTotal, int *const pPhoneResult)
{
    struct SMS_readPropertyResp resp;
    struct SysCallResp sc;
    char name[128];
    struct SMS_readPropertyReq req;
    int ret = 0;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_082aa541[3];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (pUsed == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badUsed);
    } else if (pTotal == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badTotal);
    } else if (pPhoneResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        req.storage = storage;
        resp.owner = m->owner;
        resp.used = pUsed;
        resp.total = pTotal;
        resp.result = 0;
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req,
                                               sSMS_PhoneSMSReadProperty_callDataComposeFunc, &resp,
                                               sSMS_PhoneSMSReadProperty_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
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
