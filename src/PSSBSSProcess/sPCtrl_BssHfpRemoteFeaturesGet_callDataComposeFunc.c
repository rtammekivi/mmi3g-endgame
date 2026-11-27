/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct HfpRemoteFeaturesGet_req {
    void *owner;
    int handle;
};

struct HfpRemoteFeaturesGet_resp {
    void *owner;
    int *pVersion;
    int *pData;
    void *pHfpResult;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PCtrl_BssHfpError_fromStr(const char *s, void *out) __asm__("FUN_081495a4");
int sPCtrl_BssHfpRemoteFeaturesGet_callDataComposeFunc(void *gcf, struct HfpRemoteFeaturesGet_req *req)
    __asm__("FUN_0814922c");
int sPCtrl_BssHfpRemoteFeaturesGet_respDataDecompFunc(void *gcf, struct HfpRemoteFeaturesGet_resp *resp)
    __asm__("FUN_08149294");

extern const char msg_rfgComposeBadGcf[] __asm__("s_08341aa0");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char msg_rfgHandleFailed[] __asm__("s_08341b00");
extern const char msg_rfgDecompBadGcf[] __asm__("s_08341b6c");
extern const char id_version[] __asm__("s_0833be08");
extern const char msg_rfgVersionFailed[] __asm__("s_08341bc8");
extern const char id_data[] __asm__("s_08341c34");
extern const char msg_rfgDataFailed[] __asm__("s_08341c3c");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char msg_rfgErrorFailed[] __asm__("s_08341ca8");
extern const char msg_rfgResultIdFailed[] __asm__("s_08341d14");

int sPCtrl_BssHfpRemoteFeaturesGet_callDataComposeFunc(void *gcf, struct HfpRemoteFeaturesGet_req *req)
{
    register int ret asm ("r8") = 0;

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_rfgComposeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_rfgHandleFailed);
    }
    return ret;
}

int sPCtrl_BssHfpRemoteFeaturesGet_respDataDecompFunc(void *gcf, struct HfpRemoteFeaturesGet_resp *resp)
{
    int busy;
    int *version;
    int *data;
    const char *ident;
    int ret;

    ret = 0;
    ident = 0;
    data = 0;
    version = 0;

    asm ("" : "=r" (busy));

    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_rfgDecompBadGcf);
    } else if (GCFStruct_GetInteger(gcf, id_version, &version) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_rfgVersionFailed);
    } else if (GCFStruct_GetInteger(gcf, id_data, &data) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_rfgDataFailed);
    } else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_rfgErrorFailed);
    } else if (PCtrl_BssHfpError_fromStr(ident, resp->pHfpResult) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_rfgResultIdFailed);
    } else {
        *resp->pVersion = *version;
        *resp->pData = *data;
        asm volatile ("" : : "r" (busy));
    }
    return ret;
}
