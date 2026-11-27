/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct PbftpOpen_resp {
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int BssPbftp_fromStr(const char *s, int *out) __asm__("FUN_0808a1b0");
int sDD_BssPBFTPOpen_respDataDecompFunc(void *gcf, void *arg) __asm__("FUN_08088d4c");
int DD_BssPBFTPOpen_Call(struct DD *p, int *pSvcHandle) __asm__("FUN_08088c70");

extern const char msg_badSvcHandle[] __asm__("s_08297290");
extern const char str_pbftpOpen[] __asm__("s_082972c8");
extern const char msg_initFailed[] __asm__("s_082972d8");
extern const char msg_callFailed[] __asm__("s_08297328");
extern const char msg_timeout[] __asm__("s_08297364");
extern const char msg_sendFailed[] __asm__("s_082973a0");
extern const char id_error[] __asm__("s_08292324");
extern const char id_handle[] __asm__("s_0829232c");

int DD_BssPBFTPOpen_Call(struct DD *p, int *pSvcHandle)
{
    struct SysCallResp sc = {0};
    struct PbftpOpen_resp resp;
    int ret = 1;

    if (p != 0) {
        if (pSvcHandle == 0)
            CDispatcher_SendError2Router(p->owner, msg_badSvcHandle);
        else {
            resp.handle = -1;
            resp.error = 15;
            if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_pbftpOpen, 0, 0, &resp,
                                               sDD_BssPBFTPOpen_respDataDecompFunc) != 0)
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

int sDD_BssPBFTPOpen_respDataDecompFunc(void *gcf, void *arg)
{
    struct PbftpOpen_resp *resp = arg;
    int *handle = 0;
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0
             || BssPbftp_fromStr(ident, &resp->error) != 0
             || GCFStruct_GetInteger(gcf, id_handle, &handle) != 0)
        ret = 1;
    else
        resp->handle = *handle;
    return ret;
}
