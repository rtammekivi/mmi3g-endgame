/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    int f4;
    void *sysCallMgr;
    char padc[0x18 - 0xc];
    char router[0x108 - 0x18];
    int handle;
};

struct SetEventDestination_req {
    void *owner;
    char *destination;
    int handle;
};

struct SetEventDestination_resp {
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
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int MPlayer_BssAvrcpResult_fromStr(const char *s, int *out) __asm__("FUN_081fd21c");
int MPlayer_BssAvrcpReason_fromStr(const char *s, int *out) __asm__("FUN_081fd238");
int sMediaPlayer_BssAvrcpSetEventDestination_callDataCompFunc(void *gcf, void *arg) __asm__("FUN_0822f12c");
int sMediaPlayer_BssAvrcpSetEventDestination_respDataDecompFunc(void *gcf, struct SetEventDestination_resp *resp) __asm__("FUN_0822f1b4");
int MediaPlayer_BssAvrcpSetEventDestination_Call(struct MediaPlayer *mp) __asm__("FUN_0822f054");

extern const char str_setEventDestination[] __asm__("s_08398f40");
extern const char msg_initFailed[] __asm__("s_08398f60");
extern const char msg_callFailed[] __asm__("s_08398fc8");
extern const char msg_timeout[] __asm__("s_0839902c");
extern const char msg_sendFailed[] __asm__("s_08399090");
extern const char msg_composeBadGcf[] __asm__("s_083990e8");
extern const char id_handle[] __asm__("s_08398b08");
extern const char msg_handleFailed[] __asm__("s_0839914c");
extern const char id_destination[] __asm__("s_083991b4");
extern const char msg_destinationFailed[] __asm__("s_083991c0");
extern const char msg_decompBadGcf[] __asm__("s_0839922c");
extern const char id_result[] __asm__("s_08398d74");
extern const char msg_resultFailed[] __asm__("s_08399290");
extern const char msg_resultIdFailed[] __asm__("s_08399308");
extern const char id_reason[] __asm__("s_08398e5c");
extern const char msg_reasonFailed[] __asm__("s_08399384");
extern const char msg_reasonIdFailed[] __asm__("s_083993f8");

int MediaPlayer_BssAvrcpSetEventDestination_Call(struct MediaPlayer *mp)
{
    int ret = 0;
    struct SetEventDestination_req req;
    struct SetEventDestination_resp resp;
    struct SysCallResp sc = {0};

    if (mp != 0) {
        req.owner = mp->owner;
        req.destination = mp->router;
        req.handle = mp->handle;
        resp.owner = mp->owner;
        resp.result = 1;
        ret = SysCallMgr_InitSysCallRespData(&sc, mp->router, str_setEventDestination, &req,
                                             sMediaPlayer_BssAvrcpSetEventDestination_callDataCompFunc, &resp,
                                             sMediaPlayer_BssAvrcpSetEventDestination_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(mp->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(mp->sysCallMgr, &sc, 60);
            switch (ret) {
            case 0:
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

int sMediaPlayer_BssAvrcpSetEventDestination_callDataCompFunc(void *gcf, void *arg)
{
    struct SetEventDestination_req *req = arg;
    int ret = 0;

    if (req == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_handleFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_destination, req->destination) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_destinationFailed);
    }
    return ret;
}

int sMediaPlayer_BssAvrcpSetEventDestination_respDataDecompFunc(void *gcf, struct SetEventDestination_resp *resp)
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
