/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    int f4;
    void *sysCallMgr;
    char padc[0x18 - 0xc];
    char router[0x108 - 0x18];
    int handle;
};

struct SendKeyCmd_req {
    void *owner;
    int handle;
    int key;
    int action;
};

struct SendKeyCmd_resp {
    void *owner;
    int result;
    int reason;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int MPlayer_BssAvrcpKey_toStr(int v, const char **out) __asm__("FUN_081fd294");
int MPlayer_KeyAction_toStr(int v, const char **out) __asm__("FUN_081fd2cc");
int MPlayer_BssAvrcpResult_fromStr(const char *s, int *out) __asm__("FUN_081fd21c");
int MPlayer_BssAvrcpReason_fromStr(const char *s, int *out) __asm__("FUN_081fd238");
int sMediaPlayer_BssAvrcpSendKeyCmd_callDataCompFunc(void *gcf, struct SendKeyCmd_req *req) __asm__("FUN_0822eea0");
int sMediaPlayer_BssAvrcpSendKeyCmd_respDataDecompFunc(void *gcf, struct SendKeyCmd_resp *resp) __asm__("FUN_0822ef84");
int MediaPlayer_BssAvrcpSendKeyCmd_Call(struct MediaPlayer *mp, int key, int action, int *reason) __asm__("FUN_0822edb0");

extern const char str_sendKeyCmd[] __asm__("s_08398944");
extern const char msg_initFailed[] __asm__("s_0839895c");
extern const char msg_callFailed[] __asm__("s_083989bc");
extern const char msg_timeout[] __asm__("s_08398a0c");
extern const char msg_sendFailed[] __asm__("s_08398a60");
extern const char msg_composeBadGcf[] __asm__("s_08398ab0");
extern const char id_handle[] __asm__("s_08398b08");
extern const char msg_handleFailed[] __asm__("s_08398b10");
extern const char msg_keyStrFailed[] __asm__("s_08398b70");
extern const char d_08398bdd[] __asm__("d_08398bdd");
extern const char msg_keyFailed[] __asm__("s_08398be4");
extern const char msg_actionStrFailed[] __asm__("s_08398c40");
extern const char id_action[] __asm__("s_08398cb0");
extern const char msg_actionFailed[] __asm__("s_08398cb8");
extern const char msg_decompBadGcf[] __asm__("s_08398d18");
extern const char id_result[] __asm__("s_08398d74");
extern const char msg_resultFailed[] __asm__("s_08398d7c");
extern const char msg_resultIdFailed[] __asm__("s_08398de8");
extern const char id_reason[] __asm__("s_08398e5c");
extern const char msg_reasonFailed[] __asm__("s_08398e64");
extern const char msg_reasonIdFailed[] __asm__("s_08398ecc");

int MediaPlayer_BssAvrcpSendKeyCmd_Call(struct MediaPlayer *mp, int key, int action, int *reason)
{
    int ret = 0;
    struct SendKeyCmd_req req;
    struct SendKeyCmd_resp resp;
    struct SysCallResp sc = {0};

    if (mp != 0) {
        req.owner = mp->owner;
        req.handle = mp->handle;
        req.key = key;
        req.action = action;
        resp.owner = mp->owner;
        resp.result = 1;
        ret = SysCallMgr_InitSysCallRespData(&sc, mp->router, str_sendKeyCmd, &req,
                                             sMediaPlayer_BssAvrcpSendKeyCmd_callDataCompFunc, &resp,
                                             sMediaPlayer_BssAvrcpSendKeyCmd_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(mp->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(mp->sysCallMgr, &sc, 60);
            switch (ret) {
            case 0:
                *reason = resp.reason;
                if (resp.result != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(mp->owner, msg_callFailed);
                }
                break;
            case 4:
                CDispatcher_SendError2Router(mp->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(mp->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}

int sMediaPlayer_BssAvrcpSendKeyCmd_callDataCompFunc(void *gcf, struct SendKeyCmd_req *req)
{
    int ret = 0;
    const char *s;
    int busy;

    asm ("" : "=r" (busy));

    if (req == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_handleFailed);
    } else if (MPlayer_BssAvrcpKey_toStr(req->key, &s) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_keyStrFailed);
    } else if (GCFStruct_AppendIdentFV(gcf, d_08398bdd + 3, s) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_keyFailed);
    } else if (MPlayer_KeyAction_toStr(req->action, &s) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_actionStrFailed);
    } else if (GCFStruct_AppendIdentFV(gcf, id_action, s) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_actionFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sMediaPlayer_BssAvrcpSendKeyCmd_respDataDecompFunc(void *gcf, struct SendKeyCmd_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    const char *reason = 0;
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
    } else if (MPlayer_BssAvrcpResult_fromStr(ident, &resp->result) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    } else if (GCFStruct_GetString(gcf, id_reason, &reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_reasonFailed);
    } else if (MPlayer_BssAvrcpReason_fromStr(reason, &resp->reason) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_reasonIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
