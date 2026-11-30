/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[0x5f0 - 0x5b0];
    char prefix[1];
};

struct DDPhonebookInfo;

struct DDReq {
    void *owner;
    struct DDPhonebookInfo *info;
};

struct DDResp {
    void *owner;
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
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDD_DASelectModel_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08085ed0");
int sDD_DASelectModel_respDataDecompFunc(void *gcf, struct DDResp *resp) __asm__("FUN_08085f80");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char msg_badData[] __asm__("s_0829342c");
extern const char str_sysCall[] __asm__("s_0829346c");
extern const char msg_tooLong[] __asm__("s_0829347c");
extern const char msg_initFailed[] __asm__("s_082934d0");
extern const char msg_notSupported[] __asm__("s_08293520");
extern const char msg_failed[] __asm__("s_08293554");
extern const char msg_timeout[] __asm__("s_0829359c");
extern const char msg_sendFailed[] __asm__("s_082935e4");

int DD_DASelectModel_Call(struct DD *m, struct DDPhonebookInfo *pPhoneModelData) __asm__("FUN_08085d5c");

int DD_DASelectModel_Call(struct DD *m, struct DDPhonebookInfo *pPhoneModelData)
{
    struct SysCallResp sc;
    char name[64];
    struct DDResp resp;
    struct DDReq req;
    int ret = 1;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_08290d14[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        if (pPhoneModelData == 0)
            CDispatcher_SendError2Router(m->owner, msg_badData);
        else if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63)
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            req.owner = m->owner;
            resp.owner = m->owner;
            req.info = pPhoneModelData;
            resp.result = 0;
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sDD_DASelectModel_callDataComposeFunc,
                                               &resp, sDD_DASelectModel_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp.result == 1)
                        ret = 0;
                    else if (resp.result == 2)
                        CDispatcher_SendInfo2Router(m->owner, msg_notSupported);
                    else
                        CDispatcher_SendError2Router(m->owner, msg_failed);
                    break;
                case 4:
                    CDispatcher_SendError2Router(m->owner, msg_timeout);
                    break;
                default:
                    CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                }
        }
    }
    return ret;
}
