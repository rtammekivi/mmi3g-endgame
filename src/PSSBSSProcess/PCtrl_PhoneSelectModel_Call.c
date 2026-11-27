/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct CDispatcher;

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

struct PCtrl_inst {
    int f0;
    char name[0x40];
};

struct PCtrl_PhoneModelData {
    char vendor[32];
    char model[32];
    char version[32];
};

struct PhoneSelectModel_req {
    struct CDispatcher *owner;
    struct PCtrl_PhoneModelData *pPhoneModelData;
};

struct PhoneSelectModel_resp {
    struct CDispatcher *owner;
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
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetPhoneResultID(const char *s, int *out) __asm__("FUN_08149588");
int sPCtrl_PhoneSelectModel_callDataComposeFunc(void *gcf, struct PhoneSelectModel_req *req) __asm__("FUN_08144c70");
int sPCtrl_PhoneSelectModel_respDataDecompFunc(void *gcf, struct PhoneSelectModel_resp *resp) __asm__("FUN_08144d20");
int PCtrl_PhoneSelectModel_Call(struct PCtrl *p, struct PCtrl_inst *pInstData,
                                struct PCtrl_PhoneModelData *pPhoneModelData) __asm__("FUN_08144aec");

extern const char str_empty[] __asm__("d_0833b0af+1");
extern const char msg_psmInst[] __asm__("s_0833bad8");
extern const char msg_psmModelData[] __asm__("s_0833bb18");
extern const char str_selectModel[] __asm__("s_0833bb5c");
extern const char msg_psmTooLong[] __asm__("s_0833bb6c");
extern const char msg_psmInitFailed[] __asm__("s_0833bba8");
extern const char msg_psmCallFailed[] __asm__("s_0833bc00");
extern const char msg_psmTimeout[] __asm__("s_0833bc48");
extern const char msg_psmSendFailed[] __asm__("s_0833bc90");
extern const char msg_psmComposeBadGcf[] __asm__("s_0833bcd8");
extern const char id_vendor[] __asm__("s_0833bd2c");
extern const char msg_psmVendor[] __asm__("s_0833bd34");
extern const char id_model[] __asm__("s_0833bd9c");
extern const char msg_psmModel[] __asm__("s_0833bda4");
extern const char id_version[] __asm__("s_0833be08");
extern const char msg_psmVersion[] __asm__("s_0833be10");
extern const char msg_psmDecompBadGcf[] __asm__("s_0833be74");
extern const char id_result[] __asm__("s_0833b794");
extern const char msg_psmResultFailed[] __asm__("s_0833bec4");
extern const char msg_psmResultIdFailed[] __asm__("s_0833bf28");

int PCtrl_PhoneSelectModel_Call(struct PCtrl *p, struct PCtrl_inst *pInstData,
                                struct PCtrl_PhoneModelData *pPhoneModelData)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    char name[64];
    struct PhoneSelectModel_req req;
    struct PhoneSelectModel_resp resp;

    name[0] = str_empty[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (p != 0) {
        if (pInstData == 0)
            CDispatcher_SendError2Router(p->owner, msg_psmInst);
        else if (pPhoneModelData == 0)
            CDispatcher_SendError2Router(p->owner, msg_psmModelData);
        else if (StarRec_PAL_strlen(pInstData->name) + StarRec_PAL_strlen(str_selectModel) > 63)
            CDispatcher_SendError2Router(p->owner, msg_psmTooLong);
        else {
            StarRec_PAL_strcpy(name, pInstData->name);
            StarRec_PAL_strcat(name, str_selectModel);
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            req.pPhoneModelData = pPhoneModelData;
            resp.owner = p->owner;
            resp.result = 0;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, name, &req,
                                               sPCtrl_PhoneSelectModel_callDataComposeFunc, &resp,
                                               sPCtrl_PhoneSelectModel_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_psmInitFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 40)) {
                case 0:
                    if (resp.result == 1)
                        ret = 0;
                    else
                        CDispatcher_SendError2Router(p->owner, msg_psmCallFailed);
                    break;
                case 4:
                    CDispatcher_SendError2Router(p->owner, msg_psmTimeout);
                    break;
                default:
                    CDispatcher_SendError2Router(p->owner, msg_psmSendFailed);
                }
            }
        }
    }
    return ret;
}

int sPCtrl_PhoneSelectModel_callDataComposeFunc(void *gcf, struct PhoneSelectModel_req *req)
{
    int busy;
    register int ret asm ("r10") = 0;

    asm ("" : "=r" (busy));
    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_psmComposeBadGcf);
    } else if (GCFStruct_AppendIdentFV(gcf, id_vendor, req->pPhoneModelData->vendor) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_psmVendor);
    } else if (GCFStruct_AppendIdentFV(gcf, id_model, req->pPhoneModelData->model) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_psmModel);
    } else if (GCFStruct_AppendIdentFV(gcf, id_version, req->pPhoneModelData->version) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_psmVersion);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sPCtrl_PhoneSelectModel_respDataDecompFunc(void *gcf, struct PhoneSelectModel_resp *resp)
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
        CDispatcher_SendError2Router(resp->owner, msg_psmDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_psmResultFailed);
    } else if (PCtrl_GetPhoneResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_psmResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
