/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x1c - 0x0c];
    char router[0xc4 - 0x1c];
    char prefix[1];
};

struct SMS_readSCAResp {
    char number[64];
    int type;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sSMS_PhoneSMSReadSCA_respDataDecompFunc(void *gcf, struct SMS_readSCAResp *resp) __asm__("FUN_080970bc");

extern const char d_082aa541[] __asm__("d_082aa541");
extern const char msg_badNumber[] __asm__("s_082aca34");
extern const char msg_badType[] __asm__("s_082aca70");
extern const char msg_badResult[] __asm__("s_082acab0");
extern const char str_sysCall[] __asm__("s_082acaf0");
extern const char msg_tooLong[] __asm__("s_082acb00");
extern const char msg_initFailed[] __asm__("s_082acb50");
extern const char msg_timeout[] __asm__("s_082acba4");
extern const char msg_sendFailed[] __asm__("s_082acbd8");

int SMS_PhoneSMSReadSCA_Call(struct SMS *m, char *pNumber, int len, int *pNumberType, int *pResult) __asm__("FUN_08096f1c");

int SMS_PhoneSMSReadSCA_Call(struct SMS *m, char *pNumber, int len, int *pNumberType, int *pResult)
{
    struct SMS_readSCAResp resp;
    int ret = 0;
    struct SysCallResp sc = {0};
    char name[128];

    name[0] = d_082aa541[3];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (pNumber == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badNumber);
    } else if (pNumberType == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (pResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        resp.type = 0;
        resp.result = 0;
        resp.number[0] = 0;
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, 0, 0, &resp,
                                               sSMS_PhoneSMSReadSCA_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
                switch (ret) {
                case 0:
                    StarRec_PAL_strncpy(pNumber, resp.number, len);
                    pNumber[len - 1] = 0;
                    *pNumberType = resp.type;
                    *pResult = resp.result;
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
