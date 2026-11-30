/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x18 - 0x0c];
    char router[1];
};

struct VCard_connectReq {
    void *owner;
    const char *address;
};

struct VCard_connectResp {
    void *owner;
    int result;
    int *handle;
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
int sVCard_BssOppClientConnect_callDataCompFunc(void *gcf, void *req) __asm__("FUN_0804f9f4");
int sVCard_BssOppClientConnect_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_0804fa50");

extern const char msg_badAddress[] __asm__("s_08246b28");
extern const char msg_badHandle[] __asm__("s_08246b68");
extern const char str_sysCall[] __asm__("s_08246ba8");
extern const char msg_initFailed[] __asm__("s_08246bc0");
extern const char msg_callFailed[] __asm__("s_08246c1c");
extern const char msg_timeout[] __asm__("s_08246c68");
extern const char msg_sendFailed[] __asm__("s_08246cb8");

int VCard_BssOppClientConnect_Call(struct VCard *p, const char *address, int *handle) __asm__("FUN_0804f8e4");

int VCard_BssOppClientConnect_Call(struct VCard *p, const char *address, int *handle)
{
    struct VCard_connectResp resp;
    struct SysCallResp sc = {0};
    struct VCard_connectReq req;
    int ret = 1;

    if (p != 0) {
        if (address == 0)
            CDispatcher_SendError2Router(p->owner, msg_badAddress);
        else if (handle == 0)
            CDispatcher_SendError2Router(p->owner, msg_badHandle);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            resp.owner = p->owner;
            resp.result = ret;
            req.address = address;
            resp.handle = handle;
            ret = SysCallMgr_InitSysCallRespData(&sc, p->router, str_sysCall, &req,
                                                 sVCard_BssOppClientConnect_callDataCompFunc, &resp,
                                                 sVCard_BssOppClientConnect_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 60)) {
                case 0:
                    if (resp.result != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(p->owner, msg_callFailed);
                    }
                    break;
                case 4:
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_timeout);
                    break;
                default:
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
