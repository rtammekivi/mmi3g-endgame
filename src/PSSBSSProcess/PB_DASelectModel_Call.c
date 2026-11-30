/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x60 - 0x20];
    char prefix[1];
};

struct PBReq {
    void *owner;
    void *info;
};

struct PBResp {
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
int sPB_DASelectModel_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0805a77c");
int sPB_DASelectModel_respDataDecompFunc(void *pRespGCFStruct, struct PBResp *pResp) __asm__("FUN_0805a82c");

extern const char d_0825213b[] __asm__("d_0825213b");
extern const char msg_badModelData[] __asm__("s_08254374");
extern const char str_sysCall[] __asm__("s_082543b4");
extern const char msg_tooLong[] __asm__("s_082543c4");
extern const char msg_initFailed[] __asm__("s_08254418");
extern const char msg_notSupported[] __asm__("s_08254468");
extern const char msg_failed[] __asm__("s_0825449c");
extern const char msg_timeout[] __asm__("s_082544e4");
extern const char msg_sendFailed[] __asm__("s_0825452c");

int PB_DASelectModel_Call(struct PB *m, void *pPhoneModelData) __asm__("FUN_0805a60c");

int PB_DASelectModel_Call(struct PB *m, void *pPhoneModelData)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    char name[64];
    struct PBResp resp;
    struct PBReq req;

    name[0] = d_0825213b[1];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        if (pPhoneModelData == 0)
            CDispatcher_SendError2Router(m->owner, msg_badModelData);
        else if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63)
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            req.owner = m->owner;
            resp.owner = m->owner;
            req.info = pPhoneModelData;
            resp.result = 0;
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sPB_DASelectModel_callDataComposeFunc,
                                               &resp, sPB_DASelectModel_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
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
    }
    return ret;
}
