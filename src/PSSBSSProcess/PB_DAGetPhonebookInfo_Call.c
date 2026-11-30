/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x60 - 0x20];
    char prefix[1];
};

struct SysCallResp {
    char data[0x18];
};

struct PB_infoReq {
    void *owner;
    void *info;
    const char *service;
};

struct PB_infoResp {
    void *owner;
    void *list;
    int result;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sPB_DAGetPhonebookInfo_CallDataComposeFunc(void *gcf, void *data) __asm__("FUN_0805b7d8");
int sPB_DAGetPhonebookInfo_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_0805b8a8");

extern const char d_0825213b[] __asm__("d_0825213b");
extern const char msg_badModel[] __asm__("s_0825668c");
extern const char msg_badService[] __asm__("s_082566d0");
extern const char msg_badList[] __asm__("s_0825670c");
extern const char msg_badResult[] __asm__("s_08256750");
extern const char str_sysCall[] __asm__("s_08256798");
extern const char msg_tooLong[] __asm__("s_082567ac");
extern const char msg_initFailed[] __asm__("s_08256808");
extern const char msg_timeout[] __asm__("s_08256860");
extern const char msg_sendFailed[] __asm__("s_08256894");

int PB_DAGetPhonebookInfo_Call(struct PB *m, void *pPhoneModelData, const char *pService, void *pPhonebookList,
                               int *pDataAccessResult) __asm__("FUN_0805b62c");

int PB_DAGetPhonebookInfo_Call(struct PB *m, void *pPhoneModelData, const char *pService, void *pPhonebookList,
                               int *const pDataAccessResult)
{
    int ret = 0;
    struct PB_infoReq req;
    struct PB_infoResp resp;
    struct SysCallResp sc = {0};
    char name[64];

    name[0] = d_0825213b[1];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 1;
    else if (pPhoneModelData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badModel);
    } else if (pService == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badService);
    } else if (pPhonebookList == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badList);
    } else if (pDataAccessResult == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 63) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_tooLong);
    } else {
        StarRec_PAL_strcpy(name, m->prefix);
        StarRec_PAL_strcat(name, str_sysCall);
        req.owner = m->owner;
        req.info = pPhoneModelData;
        req.service = pService;
        resp.owner = m->owner;
        resp.list = pPhonebookList;
        resp.result = ret;
        if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sPB_DAGetPhonebookInfo_CallDataComposeFunc,
                                           &resp, sPB_DAGetPhonebookInfo_respDataDecompFunc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        } else {
            switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
            case 0:
                *pDataAccessResult = resp.result;
                break;
            case 4:
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_timeout);
                break;
            default:
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
