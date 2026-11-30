/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x1c - 0x0c];
    char router[0xc4 - 0x1c];
    char prefix[1];
};

struct SMS_writeSCAReq {
    const char *number;
    int type;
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
int sSMS_PhoneSMSWriteSCA_callDataComposeFunc(void *gcf, struct SMS_writeSCAReq *req) __asm__("FUN_08096e6c");
int sSMS_PhoneSMSWriteSCA_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_08096ec8");

extern const char d_082aa541[] __asm__("d_082aa541");
extern const char msg_badNumber[] __asm__("s_082ac870");
extern const char msg_badResult[] __asm__("s_082ac8ac");
extern const char str_sysCall[] __asm__("s_082ac8ec");
extern const char msg_tooLong[] __asm__("s_082ac8fc");
extern const char msg_initFailed[] __asm__("s_082ac950");
extern const char msg_timeout[] __asm__("s_082ac9a4");
extern const char msg_sendFailed[] __asm__("s_082ac9d8");

int SMS_PhoneSMSWriteSCA_Call(struct SMS *m, const char *pNumber, int type, int *pResult) __asm__("FUN_08096d04");

int SMS_PhoneSMSWriteSCA_Call(struct SMS *m, const char *pNumber, int type, int *pResult)
{
    struct SysCallResp sc = {0};
    char name[128];
    struct SMS_writeSCAReq req;
    int resp;
    int ret = 0;

    name[0] = d_082aa541[3];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (pNumber == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badNumber);
    } else if (pResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        req.number = pNumber;
        req.type = type;
        resp = 0;
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req,
                                               sSMS_PhoneSMSWriteSCA_callDataComposeFunc, &resp,
                                               sSMS_PhoneSMSWriteSCA_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 30);
                switch (ret) {
                case 0:
                    *pResult = resp;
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
