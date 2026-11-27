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

struct NetAccessOpen_req {
    void *pDevice;
};

struct NetAccessOpen_resp {
    int handle;
    int dlci;
    int maxRead;
    int maxWrite;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PCtrl_NetAccessResultToValue(const char *name, int *out) __asm__("FUN_08149780");
int sPCtrl_NetAccessOpen_callDataComposeFunc(void *gcf, struct NetAccessOpen_req *req) __asm__("FUN_08147370");
int sPCtrl_NetAccessOpen_respDataDecompFunc(void *gcf, void *arg) __asm__("FUN_081473ac");
int PCtrl_NetAccessOpen_Call(struct PCtrl *m, char *pDevice, int *pSvcHandle, int *pDlci, int *pMaxRead,
                             int *pMaxWrite) __asm__("FUN_08147250");

extern const char msg_badDevice[] __asm__("s_0833ec60");
extern const char msg_badSvcHandle[] __asm__("s_0833ec9c");
extern const char str_netAccessOpen[] __asm__("s_0833ecd8");
extern const char msg_initFailed[] __asm__("s_0833ece8");
extern const char msg_callFailed[] __asm__("s_0833ed3c");
extern const char msg_timeout[] __asm__("s_0833ed7c");
extern const char msg_sendFailed[] __asm__("s_0833edbc");
extern const char id_device[] __asm__("s_0833ee00");
extern const char id_result[] __asm__("s_0833b794");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char id_dlci[] __asm__("s_0833d68c");
extern const char id_maxRead[] __asm__("s_0833ee08");
extern const char id_maxWrite[] __asm__("s_0833ee14");

int sPCtrl_NetAccessOpen_respDataDecompFunc(void *gcf, void *arg)
{
    struct NetAccessOpen_resp *resp = arg;
    const char *ident;
    int *handle = 0;
    int *dlci = 0;
    int *maxRead = 0;
    int *maxWrite = 0;
    int ret = 0;

    ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) ret = 1;
    else if (PCtrl_NetAccessResultToValue(ident, &resp->result) != 0) ret = 1;
    else if (GCFStruct_GetInteger(gcf, id_handle, &handle) != 0) ret = 1;
    else if (GCFStruct_GetInteger(gcf, id_dlci, &dlci) != 0) ret = 1;
    else if (GCFStruct_GetInteger(gcf, id_maxRead, &maxRead) != 0) ret = 1;
    else if (GCFStruct_GetInteger(gcf, id_maxWrite, &maxWrite) != 0) ret = 1;
    else {
        resp->dlci = *dlci;
        resp->handle = *handle;
        resp->maxRead = *maxRead;
        resp->maxWrite = *maxWrite;
    }
    return ret;
}
