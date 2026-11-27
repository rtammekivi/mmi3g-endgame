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

struct PCtrl_svcCfg {
    int type;
    char *readCallName;
    char *writeCallName;
};

struct PCtrl_inst {
    int f0;
    char name[0x40];
    char pad44[0xb8 - 0x44];
    struct PCtrl_svcCfg *pServiceCfg;
    char padbc[0x108 - 0xbc];
    int handle;
    char pad10c[0x12c - 0x10c];
    int maxRead;
    int maxWrite;
};

struct ModemOpen_req {
    void *owner;
    int handle;
    int maxRead;
    int maxWrite;
    char *readCallName;
    char *writeCallName;
};

struct ModemOpen_resp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetModemResultID(const char *s, int *out) __asm__("FUN_08149828");
int sPCtrl_ModemOpen_callDataComposeFunc(void *gcf, struct ModemOpen_req *req) __asm__("FUN_08148234");
int sPCtrl_ModemOpen_respDataDecompFunc(void *gcf, struct ModemOpen_resp *resp) __asm__("FUN_0814831c");
int PCtrl_ModemOpen_Call(struct PCtrl *p, struct PCtrl_inst *pInstData, struct PCtrl_inst *pPhone) __asm__("FUN_08147fb4");

extern const char str_empty[] __asm__("d_0833b0af+1");
extern const char msg_moInst[] __asm__("s_0833fe0c");
extern const char msg_moServiceCfg[] __asm__("s_0833fe44");
extern const char str_modemReadData[] __asm__("s_0833fe88");
extern const char msg_moReadTooLong[] __asm__("s_0833fe98");
extern const char str_modemWriteData[] __asm__("s_0833fecc");
extern const char msg_moWriteTooLong[] __asm__("s_0833fedc");
extern const char str_open[] __asm__("s_0833b16c");
extern const char msg_moTooLong[] __asm__("s_0833ff10");
extern const char msg_moInitFailed[] __asm__("s_0833ff44");
extern const char msg_moCallFailed[] __asm__("s_0833ff94");
extern const char msg_moTimeout[] __asm__("s_0833ffd0");
extern const char msg_moSendFailed[] __asm__("s_0834000c");
extern const char msg_moComposeBadGcf[] __asm__("s_0834004c");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char msg_moHandle[] __asm__("s_08340098");
extern const char id_max_read[] __asm__("s_0833ee08");
extern const char msg_moMaxRead[] __asm__("s_083400f4");
extern const char id_max_write[] __asm__("s_0833ee14");
extern const char msg_moMaxWrite[] __asm__("s_08340154");
extern const char id_write_call_name[] __asm__("s_0833b570");
extern const char msg_moWriteCallName[] __asm__("s_083401b4");
extern const char id_read_call_name[] __asm__("s_0833b5e8");
extern const char msg_moReadCallName[] __asm__("s_0834021c");
extern const char msg_moDecompBadGcf[] __asm__("s_08340284");
extern const char id_result[] __asm__("s_0833b794");
extern const char msg_moResultFailed[] __asm__("s_083402d0");
extern const char msg_moResultIdFailed[] __asm__("s_08340330");

int PCtrl_ModemOpen_Call(struct PCtrl *p, struct PCtrl_inst *pInstData, struct PCtrl_inst *pPhone)
{
    struct ModemOpen_req req;
    struct SysCallResp sc;
    char name[64];
    char readName[64];
    char writeName[64];
    struct ModemOpen_resp resp;
    int ret = 1;

    memset(&sc, 0, sizeof(sc));
    name[0] = str_empty[0];
    memset(name + 1, 0, sizeof(name) - 1);
    readName[0] = str_empty[0];
    memset(readName + 1, 0, sizeof(readName) - 1);
    {
        char *w = writeName;

        *w = str_empty[0];
        memset(w + 1, 0, sizeof(writeName) - 1);
    }
    if (p != 0) {
        if (pInstData == 0)
            CDispatcher_SendError2Router(p->owner, msg_moInst);
        else if (pInstData->pServiceCfg == 0)
            CDispatcher_SendError2Router(p->owner, msg_moServiceCfg);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            if (pPhone != 0) {
                if (StarRec_PAL_strlen(pInstData->name) + StarRec_PAL_strlen(str_modemReadData) > 63)
                    CDispatcher_SendError2Router(p->owner, msg_moReadTooLong);
                else {
                    StarRec_PAL_strcpy(readName, pPhone->name);
                    StarRec_PAL_strcat(readName, str_modemReadData);
                    req.readCallName = readName;
                }
                if (StarRec_PAL_strlen(pInstData->name) + StarRec_PAL_strlen(str_modemWriteData) > 63)
                    CDispatcher_SendError2Router(p->owner, msg_moWriteTooLong);
                else {
                    StarRec_PAL_strcpy(writeName, pPhone->name);
                    StarRec_PAL_strcat(writeName, str_modemWriteData);
                    req.writeCallName = writeName;
                }
                req.maxRead = pPhone->maxRead;
                req.maxWrite = pPhone->maxWrite;
                req.handle = 1;
            } else {
                req.writeCallName = pInstData->pServiceCfg->writeCallName;
                req.readCallName = pInstData->pServiceCfg->readCallName;
                req.maxRead = pInstData->maxRead;
                req.maxWrite = pInstData->maxWrite;
                req.handle = pInstData->handle;
            }
            resp.owner = p->owner;
            resp.result = 0;
            if (StarRec_PAL_strlen(pInstData->name) + StarRec_PAL_strlen(str_open) > 63)
                CDispatcher_SendError2Router(p->owner, msg_moTooLong);
            else {
                StarRec_PAL_strcpy(name, pInstData->name);
                StarRec_PAL_strcat(name, str_open);
                if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, name, &req,
                                                   sPCtrl_ModemOpen_callDataComposeFunc, &resp,
                                                   sPCtrl_ModemOpen_respDataDecompFunc) != 0)
                    CDispatcher_SendError2Router(p->owner, msg_moInitFailed);
                else {
                    switch (SysCallMgr_Send(p->sysCallMgr, &sc, 60)) {
                    case 0:
                        if (resp.result == 1)
                            ret = 0;
                        else
                            CDispatcher_SendError2Router(p->owner, msg_moCallFailed);
                        break;
                    case 4:
                        CDispatcher_SendError2Router(p->owner, msg_moTimeout);
                        break;
                    default:
                        CDispatcher_SendError2Router(p->owner, msg_moSendFailed);
                    }
                }
            }
        }
    }
    return ret;
}

int sPCtrl_ModemOpen_callDataComposeFunc(void *gcf, struct ModemOpen_req *req)
{
    int busy;
    int ret = 0;

    asm ("" : "=r" (busy));
    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_moComposeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_moHandle);
    } else if (GCFStruct_AppendIntFV(gcf, id_max_read, req->maxRead) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_moMaxRead);
    } else if (GCFStruct_AppendIntFV(gcf, id_max_write, req->maxWrite) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_moMaxWrite);
    } else if (GCFStruct_AppendStringFV(gcf, id_write_call_name, req->writeCallName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_moWriteCallName);
    } else if (GCFStruct_AppendStringFV(gcf, id_read_call_name, req->readCallName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_moReadCallName);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sPCtrl_ModemOpen_respDataDecompFunc(void *gcf, struct ModemOpen_resp *resp)
{
    int busy;
    const char *ident;
    int ret = 0;

    ident = 0;
    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_moDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_moResultFailed);
    } else if (PCtrl_GetModemResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_moResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
