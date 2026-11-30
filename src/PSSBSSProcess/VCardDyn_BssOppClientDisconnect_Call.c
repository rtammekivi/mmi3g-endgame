/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0xbc - 0x0c];
    char router[1];
};

struct VCardDyn_disconnectReq {
    void *owner;
    const char *address;
    int handle;
};

struct VCardDyn_disconnectResp {
    void *owner;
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
int sVCardDyn_BssOppClientDisconnect_callDataCompFunc(void *gcf, void *req) __asm__("FUN_0809f744");
int sVCardDyn_BssOppClientDisconnect_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_0809f7cc");

extern const char msg_badAddress[] __asm__("s_082ba5b0");
extern const char str_sysCall[] __asm__("s_082ba5f8");
extern const char msg_initFailed[] __asm__("s_082ba614");
extern const char msg_callFailed[] __asm__("s_082ba674");
extern const char msg_timeout[] __asm__("s_082ba6cc");
extern const char msg_sendFailed[] __asm__("s_082ba724");

int VCardDyn_BssOppClientDisconnect_Call(struct VCardDyn *p, const char *address, int handle) __asm__("FUN_0809f638");

int VCardDyn_BssOppClientDisconnect_Call(struct VCardDyn *p, const char *address, int handle)
{
    struct VCardDyn_disconnectReq req;
    struct SysCallResp sc = {0};
    struct VCardDyn_disconnectResp resp;
    int ret = 1;

    if (p != 0) {
        if (address == 0)
            CDispatcher_SendError2Router(p->owner, msg_badAddress);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            resp.owner = p->owner;
            resp.result = ret;
            req.address = address;
            req.handle = handle;
            ret = SysCallMgr_InitSysCallRespData(&sc, p->router, str_sysCall, &req,
                                                 sVCardDyn_BssOppClientDisconnect_callDataCompFunc, &resp,
                                                 sVCardDyn_BssOppClientDisconnect_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(p->sysCallMgr, &sc, 60);
                switch (ret) {
                case 0:
                    if (resp.result != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(p->owner, msg_callFailed);
                    }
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
