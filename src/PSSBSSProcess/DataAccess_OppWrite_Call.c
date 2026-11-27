/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess_opp {
    char pad0[0xb4];
    char buf[1];
};

struct DataAccess {
    void *owner;
    char pad4[0x90 - 4];
    void *sysCallMgr;
    char pad94[0x98 - 0x94];
    const char *srcAddr;
    char pad9c[0x154 - 0x9c];
    struct DataAccess_opp *opp;
};

struct OppWrite_req {
    void *da;
    void *opp;
    void *buf;
    int handle;
};

struct OppWrite_resp {
    struct DataAccess *da;
    int error;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n);
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDA_BssOppWrite_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_080bbde8");
int sDA_BssOppWrite_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080bbfe4");
int DataAccess_OppWrite_Call(struct DataAccess *da, void *pOppObject, void *pParserObject,
                             const char *pSysCallName, int handle, int *pResponse) __asm__("FUN_080bbce8");

extern const char msg_badOppObject[] __asm__("s_082dbfe4");
extern const char msg_badParserObject[] __asm__("s_082dc01c");
extern const char msg_badSysCallName[] __asm__("s_082dc058");
extern const char msg_badResponse[] __asm__("s_082dc090");
extern const char msg_initFailed[] __asm__("s_082dc0c8");

int DataAccess_OppWrite_Call(struct DataAccess *da, void *pOppObject, void *pParserObject,
                             const char *pSysCallName, int handle, int *pResponse)
{
    int ret = 0;
    struct OppWrite_req req;
    struct SysCallResp sc;
    struct OppWrite_resp resp;

    memset(&sc, 0, sizeof(sc));
    if (da == 0 || da->owner == 0)
        ;
    else if (pOppObject == 0)
        CDispatcher_SendError2Router(da->owner, msg_badOppObject);
    else if (pParserObject == 0)
        CDispatcher_SendError2Router(da->owner, msg_badParserObject);
    else if (pSysCallName == 0)
        CDispatcher_SendError2Router(da->owner, msg_badSysCallName);
    else if (pResponse == 0)
        CDispatcher_SendError2Router(da->owner, msg_badResponse);
    else {
        req.da = da;
        req.opp = da->opp;
        req.buf = da->opp->buf;
        req.handle = handle;
        resp.da = da;
        resp.error = 1;
        if (SysCallMgr_InitSysCallRespData(&sc, da->srcAddr, pSysCallName, &req,
                                           sDA_BssOppWrite_callDataComposeFunc, &resp,
                                           sDA_BssOppWrite_respDataDecompFunc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_initFailed);
        } else {
            ret = SysCallMgr_Send(da->sysCallMgr, &sc, 300);
            *pResponse = resp.error;
        }
    }
    return ret;
}
