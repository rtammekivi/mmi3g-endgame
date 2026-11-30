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
    struct DD *m;
    int index;
    const char *name;
    const char *number;
    int numberType;
    int category;
    int phonebook;
};

struct DDResp {
    struct DD *m;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDeviceData_CreateSysCallName(struct DD *m, const char *pPrefix, const char *pSysCall, char *completeSysCall) __asm__("FUN_08083cb0");
int sDD_PhoneEditPhonebookEntry_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_080885b0");
int sDD_PhoneEditPhonebookEntry_respDataDecompFunc(void *gcf, struct DDResp *resp) __asm__("FUN_08088710");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char str_sysCall[] __asm__("s_082964ac");
extern const char msg_initFailed[] __asm__("s_082964c0");
extern const char msg_timeout[] __asm__("s_0829651c");
extern const char msg_sendFailed[] __asm__("s_08296554");

int DD_PhoneEditPhonebookEntry_Call(struct DD *m, int index, const char *name, const char *number, int numberType,
                                    int category, int phonebook) __asm__("FUN_08088474");

int DD_PhoneEditPhonebookEntry_Call(struct DD *m, int index, const char *name, const char *number, int numberType,
                                    int category, int phonebook)
{
    struct DDReq req;
    struct SysCallResp sc = {0};
    char sysCall[64];
    struct DDResp resp;
    int ret;

    sysCall[0] = d_08290d14[0];
    memset(sysCall + 1, 0, sizeof(sysCall) - 1);
    if (m == 0)
        ret = 2;
    else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        req.m = m;
        req.index = index;
        req.name = name;
        req.number = number;
        req.numberType = numberType;
        req.category = category;
        req.phonebook = phonebook;
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        resp.m = m;
        resp.result = 0;
        ret = sDeviceData_CreateSysCallName(m, m->prefix, str_sysCall, sysCall);
        if (ret == 0) {
            ret = SysCallMgr_InitSysCallRespData(&sc, m->router, sysCall, &req,
                                                 sDD_PhoneEditPhonebookEntry_callDataComposeFunc, &resp,
                                                 sDD_PhoneEditPhonebookEntry_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 10);
                switch (ret) {
                case 0:
                    if (resp.result != 1)
                        ret = 1;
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
    }
    return ret;
}
