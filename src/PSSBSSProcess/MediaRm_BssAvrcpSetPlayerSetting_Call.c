/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    int f4;
    void *sysCallMgr;
    char padc[0x18 - 0xc];
    char router[0x26c - 0x18];
    int handle;
};

struct SetPlayerSetting_req {
    void *owner;
    int handle;
    int attr;
    int value;
};

struct SetPlayerSetting_resp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int MediaRm_GetBssAvrcpResultID(const char *s, int *out) __asm__("FUN_08231114");
int MediaRm_BssAvrcpSetPlayerSetting_Call(struct MediaRm *m, int attr, int value) __asm__("FUN_08230d6c");
int sMediaRm_BssAvrcpSetPlayerSetting_callDataCompFunc(void *gcf, struct SetPlayerSetting_req *req) __asm__("FUN_08230e60");
int sMediaRm_BssAvrcpSetPlayerSetting_respDataDecompFunc(void *gcf, struct SetPlayerSetting_resp *resp) __asm__("FUN_08230f6c");

extern const char str_setPlayerSettingValues[] __asm__("s_0839b674");
extern const char msg_initFailed[] __asm__("s_0839b698");
extern const char msg_callFailed[] __asm__("s_0839b6f8");
extern const char msg_timeout[] __asm__("s_0839b758");
extern const char msg_sendFailed[] __asm__("s_0839b7b8");
extern const char msg_composeBadGcf[] __asm__("s_0839b80c");
extern const char id_handle[] __asm__("s_0839a8f0");
extern const char msg_handleFailed[] __asm__("s_0839b868");
extern const char id_playerAttribIdList[] __asm__("s_0839b384");
extern const char msg_initListFailed[] __asm__("s_0839b8c4");
extern const char msg_appendIntListFailed[] __asm__("s_0839b928");
extern const char msg_appendFailed[] __asm__("s_0839b984");
extern const char id_playerValueIdList[] __asm__("s_0839b5e4");
extern const char msg_decompBadGcf[] __asm__("s_0839b9d8");
extern const char id_result[] __asm__("s_0839a2a8");
extern const char msg_resultFailed[] __asm__("s_0839ba34");
extern const char msg_resultIdFailed[] __asm__("s_0839baa4");

int MediaRm_BssAvrcpSetPlayerSetting_Call(struct MediaRm *m, int attr, int value)
{
    int ret = 0;
    int failed = 0;
    struct SetPlayerSetting_req req;
    struct SysCallResp sc = {0};
    struct SetPlayerSetting_resp resp;

    if (m != 0) {
        req.owner = m->owner;
        req.handle = m->handle;
        req.attr = attr;
        req.value = value;
        resp.result = 1;
        resp.owner = m->owner;
        ret = SysCallMgr_InitSysCallRespData(&sc, m->router, str_setPlayerSettingValues, &req,
                                             sMediaRm_BssAvrcpSetPlayerSetting_callDataCompFunc, &resp,
                                             sMediaRm_BssAvrcpSetPlayerSetting_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
            switch (ret) {
            case 0:
                if (resp.result != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                }
                break;
            case 4:
                CDispatcher_SendError2Router(m->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    if (ret != 0)
        failed = 1;
    return failed;
}

int sMediaRm_BssAvrcpSetPlayerSetting_callDataCompFunc(void *gcf, struct SetPlayerSetting_req *req)
{
    int ret = 0;
    void *attrs = 0;
    void *values = 0;

    if (req == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_handleFailed);
    } else if (GCFStruct_InitListFV(&attrs, id_playerAttribIdList) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_initListFailed);
    }
    if (GCFStruct_AppendIntListFV(attrs, req->attr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_appendIntListFailed);
    } else if (GCFStruct_AppendFV(gcf, attrs) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_appendFailed);
    } else if (GCFStruct_InitListFV(&values, id_playerValueIdList) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_initListFailed);
    }
    if (GCFStruct_AppendIntListFV(values, req->value) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_appendIntListFailed);
    } else if (GCFStruct_AppendFV(gcf, values) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_appendFailed);
    }
    return ret;
}

int sMediaRm_BssAvrcpSetPlayerSetting_respDataDecompFunc(void *gcf, struct SetPlayerSetting_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    int busy;

    asm ("" : "=r" (busy));

    if (resp == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (MediaRm_GetBssAvrcpResultID(ident, &resp->result) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
