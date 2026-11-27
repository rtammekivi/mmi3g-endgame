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

struct PCtrl_svcCfg {
    int type;
    char *readCallName;
    char *writeCallName;
};

struct PCtrl_inst {
    int f0;
    char name[0x40];
    int phoneType;
    int f48;
    int nAtcHandles;
    int nModemHandles;
    char pad54[0xb8 - 0x54];
    struct PCtrl_svcCfg *pServiceCfg;
};

struct PhoneOpen_req {
    struct CDispatcher *owner;
    int *handles;
    int nAtcHandles;
    int nModemHandles;
    int phoneType;
    char *readCallName;
    char *writeCallName;
    int hfpVersion;
    int remoteFeatures;
};

struct PhoneOpen_resp {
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
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetPhoneTypeString(int value, const char **s) __asm__("FUN_08149614");
int PCtrl_GetPhoneResultID(const char *s, int *out) __asm__("FUN_08149588");
int sPCtrl_PhoneOpen_callDataComposeFunc(void *gcf, struct PhoneOpen_req *req) __asm__("FUN_08144658");
int sPCtrl_PhoneOpen_respDataDecompFunc(void *gcf, struct PhoneOpen_resp *resp) __asm__("FUN_08144870");
int PCtrl_PhoneOpen_Call(struct PCtrl *p, struct PCtrl_inst *pInstData, int *pHandles, int hfpVersion, int remoteFeatures) __asm__("FUN_081444a0");

extern const char str_empty[] __asm__("d_0833b0af+1");
extern const char msg_poInst[] __asm__("s_0833b0f0");
extern const char msg_poServiceCfg[] __asm__("s_0833b128");
extern const char str_open[] __asm__("s_0833b16c");
extern const char msg_poTooLong[] __asm__("s_0833b174");
extern const char msg_poInitFailed[] __asm__("s_0833b1a8");
extern const char msg_poCallFailed[] __asm__("s_0833b1f8");
extern const char msg_poTimeout[] __asm__("s_0833b234");
extern const char msg_poSendFailed[] __asm__("s_0833b270");
extern const char msg_poComposeBadGcf[] __asm__("s_0833b2b0");
extern const char msg_poTypeString[] __asm__("s_0833b300");
extern const char id_atc_handles[] __asm__("s_0833b35c");
extern const char msg_poInitList[] __asm__("s_0833b368");
extern const char msg_poAppendIntList[] __asm__("s_0833b3c4");
extern const char msg_poAppendAtc[] __asm__("s_0833b428");
extern const char id_modem_handles[] __asm__("s_0833b48c");
extern const char msg_poAppendModem[] __asm__("s_0833b49c");
extern const char id_phone_type[] __asm__("s_0833b500");
extern const char msg_poPhoneType[] __asm__("s_0833b50c");
extern const char id_write_call_name[] __asm__("s_0833b570");
extern const char msg_poWriteCallName[] __asm__("s_0833b580");
extern const char id_read_call_name[] __asm__("s_0833b5e8");
extern const char msg_poReadCallName[] __asm__("s_0833b5f8");
extern const char id_hfp_version[] __asm__("s_0833b660");
extern const char msg_poHfpVersion[] __asm__("s_0833b66c");
extern const char id_remote_features[] __asm__("s_0833b6d0");
extern const char msg_poRemoteFeatures[] __asm__("s_0833b6e0");
extern const char msg_poDecompBadGcf[] __asm__("s_0833b748");
extern const char id_result[] __asm__("s_0833b794");
extern const char msg_poResultFailed[] __asm__("s_0833b79c");
extern const char msg_poResultIdFailed[] __asm__("s_0833b7fc");

int PCtrl_PhoneOpen_Call(struct PCtrl *p, struct PCtrl_inst *pInstData, int *pHandles, int hfpVersion, int remoteFeatures)
{
    int ret = 1;
    struct PhoneOpen_req req;
    struct SysCallResp sc = {0};
    char name[64];
    struct PhoneOpen_resp resp;

    name[0] = str_empty[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (p != 0) {
        if (pInstData == 0)
            CDispatcher_SendError2Router(p->owner, msg_poInst);
        else if (pInstData->pServiceCfg == 0)
            CDispatcher_SendError2Router(p->owner, msg_poServiceCfg);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.writeCallName = pInstData->pServiceCfg->writeCallName;
            req.owner = p->owner;
            req.readCallName = pInstData->pServiceCfg->readCallName;
            req.nAtcHandles = pInstData->nAtcHandles;
            req.handles = pHandles;
            req.nModemHandles = pInstData->nModemHandles;
            req.hfpVersion = hfpVersion;
            resp.owner = p->owner;
            req.phoneType = pInstData->phoneType;
            req.remoteFeatures = remoteFeatures;
            resp.result = 0;
            if (StarRec_PAL_strlen(pInstData->name) + StarRec_PAL_strlen(str_open) > 63)
                CDispatcher_SendError2Router(p->owner, msg_poTooLong);
            else {
                StarRec_PAL_strcpy(name, pInstData->name);
                StarRec_PAL_strcat(name, str_open);
                if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, name, &req,
                                                   sPCtrl_PhoneOpen_callDataComposeFunc, &resp,
                                                   sPCtrl_PhoneOpen_respDataDecompFunc) != 0)
                    CDispatcher_SendError2Router(p->owner, msg_poInitFailed);
                else {
                    switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
                    case 0:
                        if (resp.result == 1)
                            ret = 0;
                        else
                            CDispatcher_SendError2Router(p->owner, msg_poCallFailed);
                        break;
                    case 4:
                        CDispatcher_SendError2Router(p->owner, msg_poTimeout);
                        break;
                    default:
                        CDispatcher_SendError2Router(p->owner, msg_poSendFailed);
                    }
                }
            }
        }
    }
    return ret;
}

int sPCtrl_PhoneOpen_callDataComposeFunc(void *gcf, struct PhoneOpen_req *req)
{
    int ret = 0;
    const char *type = 0;
    void *list = 0;
    int i;

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_poComposeBadGcf);
    } else if (PCtrl_GetPhoneTypeString(req->phoneType, &type) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_poTypeString);
    } else {
        if (GCFStruct_InitListFV(&list, id_atc_handles) != 0) {
            CDispatcher_SendError2Router(req->owner, msg_poInitList);
            ret = 1;
        } else {
            i = 0;
            while (i < req->nAtcHandles && ret == 0) {
                if (GCFStruct_AppendIntListFV(list, req->handles[i]) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(req->owner, msg_poAppendIntList);
                } else
                    i++;
            }
            if (ret == 0) {
                if (GCFStruct_AppendFV(gcf, list) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(req->owner, msg_poAppendAtc);
                } else {
                    list = 0;
                    if (GCFStruct_InitListFV(&list, id_modem_handles) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(req->owner, msg_poInitList);
                    } else {
                        while (i < req->nAtcHandles + req->nModemHandles && ret == 0) {
                            if (GCFStruct_AppendIntListFV(list, req->handles[i]) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(req->owner, msg_poAppendIntList);
                            } else
                                i++;
                        }
                    }
                    if (ret == 0) {
                        if (GCFStruct_AppendFV(gcf, list) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(req->owner, msg_poAppendModem);
                        } else if (GCFStruct_AppendIdentFV(gcf, id_phone_type, type) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(req->owner, msg_poPhoneType);
                        } else if (GCFStruct_AppendStringFV(gcf, id_write_call_name, req->writeCallName) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(req->owner, msg_poWriteCallName);
                        } else if (GCFStruct_AppendStringFV(gcf, id_read_call_name, req->readCallName) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(req->owner, msg_poReadCallName);
                        } else if (GCFStruct_AppendIntFV(gcf, id_hfp_version, req->hfpVersion) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(req->owner, msg_poHfpVersion);
                        } else if (GCFStruct_AppendIntFV(gcf, id_remote_features, req->remoteFeatures) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(req->owner, msg_poRemoteFeatures);
                        }
                    }
                }
            }
        }
    }
    return ret;
}

int sPCtrl_PhoneOpen_respDataDecompFunc(void *gcf, struct PhoneOpen_resp *resp)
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
        CDispatcher_SendError2Router(resp->owner, msg_poDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_poResultFailed);
    } else if (PCtrl_GetPhoneResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_poResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
