/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x2b8 - 0x20];
    char phonePrefix[1];
};

struct PB_pbProperties {
    long used;
    long total;
    long firstIndex;
    long lastIndex;
};

struct PB_propertyReq {
    void *owner;
    int type;
};

struct PB_propertyResp {
    void *owner;
    struct PB_pbProperties *pProperties;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sPB_PhoneReadPbProperty_callDataComposeFunc(void *gcf, void *data) __asm__("FUN_08058a10");
int sPB_PhoneReadPbProperty_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08058aa4");

extern const char d_0825213b[] __asm__("d_0825213b");
extern const char msg_badProperties[] __asm__("s_082521bc");
extern const char msg_badResult[] __asm__("s_08252204");
extern const char str_sysCall[] __asm__("s_0825224c");
extern const char msg_tooLong[] __asm__("s_08252264");
extern const char msg_initFailed[] __asm__("s_082522c8");
extern const char msg_timeout[] __asm__("s_08252328");
extern const char msg_sendFailed[] __asm__("s_08252364");

int PB_PhoneReadPhonebookProperty_Call(struct PB *m, int type, struct PB_pbProperties *pProperties,
                                       int *pPhoneResult) __asm__("FUN_08058884");

int PB_PhoneReadPhonebookProperty_Call(struct PB *m, int type, struct PB_pbProperties *pProperties,
                                       int *pPhoneResult)
{
    struct PB_propertyResp resp;
    struct SysCallResp sc = {0};
    char name[128];
    struct PB_propertyReq req;
    int ret = 0;

    name[0] = d_0825213b[1];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (pProperties == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badProperties);
    } else if (pPhoneResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        req.owner = m->owner;
        pProperties->used = 0;
        pProperties->total = 0;
        pProperties->firstIndex = 0;
        pProperties->lastIndex = 0;
        resp.result = ret;
        resp.owner = m->owner;
        resp.pProperties = pProperties;
        req.type = type;
        if (StarRec_PAL_strlen(m->phonePrefix) + StarRec_PAL_strlen(str_sysCall) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->phonePrefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sPB_PhoneReadPbProperty_callDataComposeFunc,
                                               &resp, sPB_PhoneReadPbProperty_respDataDecompFunc) != 0) {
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
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
