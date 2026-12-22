/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    int f4;
    void *sysCallMgr;
    char padc[0x18 - 0xc];
    char router[0x26c - 0x18];
    int handle;
};

struct GetPlayerSetting_req {
    void *owner;
    int handle;
    int attr;
};

struct GetPlayerSetting_resp {
    void *owner;
    int result;
    int value;
};

struct SysCallResp {
    char data[0x18];
};

struct GCFStruct {
    char pad0[0x18];
    void *fields;
};

struct GCFNode {
    struct GCFNode *next;
    char pad4[0x14 - 4];
    void *value;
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
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GCFNode **node) __asm__("FUN_08047660");
int MediaRm_GetBssAvrcpResultID(const char *s, int *out) __asm__("FUN_08231114");
int MediaRm_BssAvrcpGetPlayerSetting_Call(struct MediaRm *m, int attr, int *value) __asm__("FUN_08230af4");
int sMediaRm_BssAvrcpGetPlayerSetting_callDataCompFunc(void *gcf, struct GetPlayerSetting_req *req) __asm__("FUN_08230bec");
int sMediaRm_BssAvrcpGetPlayerSetting_respDataDecompFunc(void *gcf, struct GetPlayerSetting_resp *resp) __asm__("FUN_08230cb0");

extern const char str_getPlayerSettingValues[] __asm__("s_0839b134");
extern const char msg_initFailed[] __asm__("s_0839b158");
extern const char msg_callFailed[] __asm__("s_0839b1b8");
extern const char msg_timeout[] __asm__("s_0839b218");
extern const char msg_sendFailed[] __asm__("s_0839b278");
extern const char msg_composeBadGcf[] __asm__("s_0839b2cc");
extern const char id_handle[] __asm__("s_0839a8f0");
extern const char msg_handleFailed[] __asm__("s_0839b328");
extern const char id_playerAttribIdList[] __asm__("s_0839b384");
extern const char msg_initListFailed[] __asm__("s_0839b398");
extern const char msg_appendIntListFailed[] __asm__("s_0839b3fc");
extern const char msg_appendFailed[] __asm__("s_0839b458");
extern const char msg_decompBadGcf[] __asm__("s_0839b4ac");
extern const char id_result[] __asm__("s_0839a2a8");
extern const char msg_resultFailed[] __asm__("s_0839b508");
extern const char msg_resultIdFailed[] __asm__("s_0839b578");
extern const char id_playerValueIdList[] __asm__("s_0839b5e4");
extern const char msg_valueListFailed[] __asm__("s_0839b5f8");

int MediaRm_BssAvrcpGetPlayerSetting_Call(struct MediaRm *m, int attr, int *value)
{
    int ret = 0;
    int failed = 0;
    struct GetPlayerSetting_req req;
    struct GetPlayerSetting_resp resp;
    struct SysCallResp sc = {0};

    if (m != 0) {
        req.owner = m->owner;
        req.handle = m->handle;
        req.attr = attr;
        resp.result = 1;
        resp.owner = m->owner;
        ret = SysCallMgr_InitSysCallRespData(&sc, m->router, str_getPlayerSettingValues, &req,
                                             sMediaRm_BssAvrcpGetPlayerSetting_callDataCompFunc, &resp,
                                             sMediaRm_BssAvrcpGetPlayerSetting_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
            switch (ret) {
            case 0:
                if (resp.result != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                } else
                    *value = resp.value;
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

int sMediaRm_BssAvrcpGetPlayerSetting_callDataCompFunc(void *gcf, struct GetPlayerSetting_req *req)
{
    int ret = 0;
    void *list = 0;

    if (req == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_handleFailed);
    } else if (GCFStruct_InitListFV(&list, id_playerAttribIdList) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_initListFailed);
    }
    if (GCFStruct_AppendIntListFV(list, req->attr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_appendIntListFailed);
    } else if (GCFStruct_AppendFV(gcf, list) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_appendFailed);
    }
    return ret;
}

int sMediaRm_BssAvrcpGetPlayerSetting_respDataDecompFunc(void *gcf, struct GetPlayerSetting_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    struct GCFNode *list = 0;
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
    } else if (({ int r_ = GCFStruct_GetNextFV4Name(((struct GCFStruct *)gcf)->fields, id_playerValueIdList, &list);
                  asm volatile ("" : : "r" (busy));
                  r_; }) != 0 || list->value == 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_valueListFailed);
    } else
        resp->value = (int)((struct GCFNode *)list->value)->value;
    return ret;
}
