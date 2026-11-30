/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0xbc - 0x0c];
    char router[1];
};

struct VCardDyn_instPropsReq {
    void *owner;
    void *instance;
};

struct VCardDyn_instPropsResp {
    void *owner;
    char *address;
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
int sVCardDyn_PhoneCtrlGetInstProps_CallDataComposeFunc(void *gcf, void *req) __asm__("FUN_080a00b0");
int sVCardDyn_PhoneCtrlGetInstProps_RespDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080a010c");

extern const char msg_badInstance[] __asm__("s_082bb4b4");
extern const char msg_badAddress[] __asm__("s_082bb4fc");
extern const char str_sysCall[] __asm__("s_082bb544");
extern const char msg_initFailed[] __asm__("s_082bb564");
extern const char msg_timeout[] __asm__("s_082bb5c4");
extern const char msg_sendFailed[] __asm__("s_082bb600");

int VCardDyn_PhoneCtrlGetInstProps_Call(struct VCardDyn *p, void *instance, char *address) __asm__("FUN_0809ffa0");

int VCardDyn_PhoneCtrlGetInstProps_Call(struct VCardDyn *p, void *instance, char *address)
{
    struct VCardDyn_instPropsResp resp;
    struct SysCallResp sc = {0};
    struct VCardDyn_instPropsReq req;
    int ret = 1;

    if (p != 0) {
        if (instance == 0)
            CDispatcher_SendError2Router(p->owner, msg_badInstance);
        else if (address == 0)
            CDispatcher_SendError2Router(p->owner, msg_badAddress);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            resp.owner = p->owner;
            resp.result = 0;
            req.instance = instance;
            resp.address = address;
            if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_sysCall, &req,
                                               sVCardDyn_PhoneCtrlGetInstProps_CallDataComposeFunc, &resp,
                                               sVCardDyn_PhoneCtrlGetInstProps_RespDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp.result == 1)
                        ret = 0;
                    break;
                case 4:
                    CDispatcher_SendError2Router(p->owner, msg_timeout);
                    break;
                default:
                    CDispatcher_SendError2Router(p->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
