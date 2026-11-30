/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[52 - 0x0c];
    char prefix[0x5b0 - 52];
    char router[1];
};

struct DDReq {
    void *owner;
    int storage;
};

struct DDResp {
    void *owner;
    void *prop;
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
int sDD_PhoneReadPbProperty_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08083ef8");
int sDD_PhoneReadPbProperty_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08083f88");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char msg_badProperties[] __asm__("s_08290d94");
extern const char msg_badResult[] __asm__("s_08290ddc");
extern const char str_sysCall[] __asm__("s_08290e24");
extern const char msg_tooLong[] __asm__("s_08290e3c");
extern const char msg_initFailed[] __asm__("s_08290ea0");
extern const char msg_timeout[] __asm__("s_08290f00");
extern const char msg_sendFailed[] __asm__("s_08290f3c");

int DD_PhoneReadPhonebookProperty_Call(struct DD *m, int storage, void *pProperties, int *pResult)
    __asm__("FUN_08083d70");

int DD_PhoneReadPhonebookProperty_Call(struct DD *m, int storage, void *pProperties, int *pResult)
{
    struct DDResp resp;
    struct SysCallResp sc = {0};
    char name[128];
    struct DDReq req;
    int ret = 0;

    name[0] = d_08290d14[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (pProperties == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badProperties);
    } else if (pResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        resp.result = 0;
        req.owner = m->owner;
        resp.prop = pProperties;
        resp.owner = m->owner;
        req.storage = storage;
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sDD_PhoneReadPbProperty_callDataComposeFunc,
                                               &resp, sDD_PhoneReadPbProperty_respDataDecompFunc) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 120);
                switch (ret) {
                case 0:
                    *pResult = resp.result;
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
