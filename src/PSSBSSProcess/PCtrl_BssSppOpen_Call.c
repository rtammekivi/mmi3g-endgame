/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_svc {
    int f0;
    void *router;
};

struct PCtrl {
    void *owner;
    struct PCtrl_svc *svc;
    char pad8[0x1c - 8];
    void *sysCallMgr;
};

struct SppOpen_resp {
    int handle;
    int error;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PCtrl_BssError_fromStr(const char *s, void *out) __asm__("FUN_081495c0");
int sPCtrl_BssSppOpen_respDataDecompFunc(void *gcf, void *arg) __asm__("FUN_081457ec");
int PCtrl_BssSppOpen_Call(struct PCtrl *p, int *pSvcHandle) __asm__("FUN_08145714");

extern const char msg_badSvcHandle[] __asm__("s_0833c7e0");
extern const char str_sppOpen[] __asm__("s_0833c81c");
extern const char msg_initFailed[] __asm__("s_0833c82c");
extern const char msg_callFailed[] __asm__("s_0833c87c");
extern const char msg_timeout[] __asm__("s_0833c8bc");
extern const char msg_sendFailed[] __asm__("s_0833c8fc");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char id_handle[] __asm__("s_0833aa74");

int PCtrl_BssSppOpen_Call(struct PCtrl *p, int *pSvcHandle)
{
    struct SysCallResp sc = {0};
    struct SppOpen_resp resp;
    int ret = 1;

    if (p != 0) {
        if (pSvcHandle == 0)
            CDispatcher_SendError2Router(p->owner, msg_badSvcHandle);
        else {
            resp.handle = -1;
            resp.error = 3;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_sppOpen, 0, 0, &resp,
                                               sPCtrl_BssSppOpen_respDataDecompFunc) != 0)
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

int sPCtrl_BssSppOpen_respDataDecompFunc(void *gcf, void *arg)
{
    struct SppOpen_resp *resp = arg;
    int *handle = 0;
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0
             || PCtrl_BssError_fromStr(ident, &resp->error) != 0
             || GCFStruct_GetInteger(gcf, id_handle, &handle) != 0)
        ret = 1;
    else
        resp->handle = *handle;
    return ret;
}
