/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct DD_serviceListReq {
    void *owner;
    const char *address;
};

struct DD_serviceListResp {
    void *owner;
    int result;
    void *serviceList;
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
int sDD_BssGapServiceListGet_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08089910");
int sDD_BssGapServiceListGet_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08089960");

extern const char msg_badAddress[] __asm__("s_0829802c");
extern const char msg_badList[] __asm__("s_0829806c");
extern const char str_sysCall[] __asm__("s_082980b0");
extern const char msg_initFailed[] __asm__("s_082980c8");
extern const char msg_callFailed[] __asm__("s_08298120");
extern const char msg_timeout[] __asm__("s_0829816c");
extern const char msg_sendFailed[] __asm__("s_082981b8");

int DD_BssGapServiceListGet_Call(struct DD *p, const char *address, void *serviceList) __asm__("FUN_080897f8");

int DD_BssGapServiceListGet_Call(struct DD *p, const char *address, void *serviceList)
{
    struct DD_serviceListResp resp;
    struct SysCallResp sc = {0};
    struct DD_serviceListReq req;
    int ret = 1;

    if (p != 0) {
        if (address == 0)
            CDispatcher_SendError2Router(p->owner, msg_badAddress);
        else if (serviceList == 0)
            CDispatcher_SendError2Router(p->owner, msg_badList);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            resp.owner = p->owner;
            resp.result = 3;
            req.address = address;
            resp.serviceList = serviceList;
            if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_sysCall, &req,
                                               sDD_BssGapServiceListGet_callDataComposeFunc, &resp,
                                               sDD_BssGapServiceListGet_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp.result == 0)
                        ret = 0;
                    else
                        CDispatcher_SendError2Router(p->owner, msg_callFailed);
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
