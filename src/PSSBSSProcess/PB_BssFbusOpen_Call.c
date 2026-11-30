/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[1];
};

struct FbusOpen_req {
    void *owner;
    int mode;
};

struct FbusOpen_resp {
    void *owner;
    int handle;
    int error;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sPB_BssFbusOpen_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_0805ab40");
int sPB_BssFbusOpen_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_0805abcc");
int PB_BssFbusOpen_Call(struct PB *p, int mode, int *pSvcHandle) __asm__("FUN_0805aa50");

extern const char msg_badSvcHandle[] __asm__("s_08254d88");
extern const char str_open[] __asm__("s_08254dc0");
extern const char msg_initFailed[] __asm__("s_08254dd0");
extern const char msg_callFailed[] __asm__("s_08254e20");
extern const char msg_timeout[] __asm__("s_08254e5c");
extern const char msg_sendFailed[] __asm__("s_08254e98");

int PB_BssFbusOpen_Call(struct PB *p, int mode, int *pSvcHandle)
{
    struct FbusOpen_resp resp;
    struct SysCallResp sc = {0};
    struct FbusOpen_req req;
    int ret = 1;

    if (p != 0) {
        if (pSvcHandle == 0)
            CDispatcher_SendError2Router(p->owner, msg_badSvcHandle);
        else {
            req.mode = mode;
            req.owner = p->owner;
            resp.owner = p->owner;
            resp.handle = -1;
            resp.error = 2;
            if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_open, &req, sPB_BssFbusOpen_callDataComposeFunc,
                                               &resp, sPB_BssFbusOpen_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp.error == 0) {
                        ret = 0;
                        *pSvcHandle = resp.handle;
                    } else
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
