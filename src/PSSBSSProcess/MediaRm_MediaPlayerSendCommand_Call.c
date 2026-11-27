/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    int f4;
    void *sysCallMgr;
    char padc[0x18 - 0xc];
    char router[0x98 - 0x18];
    char name[0x40];
};

struct SendCommand_req {
    void *owner;
    int command;
};

struct SendCommand_resp {
    void *owner;
    int result;
};

struct SetEventDestination_req {
    void *owner;
    char *destination;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int MediaRm_MediaPlayerCommandString(int cmd, const char **out) __asm__("FUN_082310dc");
int MediaRm_MediaPlayerResultID(const char *s, int *out) __asm__("FUN_08231088");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int MediaRm_MediaPlayerSendCommand_Call(struct MediaRm *m, int command) __asm__("FUN_08230240");
int sMediaRm_MediaPlayerSendCommand_callDataCompFunc(void *gcf, struct SendCommand_req *req) __asm__("FUN_0823035c");
int sMediaRm_MediaPlayerSendCommand_respDataDecompFunc(void *gcf, struct SendCommand_resp *resp) __asm__("FUN_082303e4");
int MediaRm_MediaPlayerSetEventDestination_Call(struct MediaRm *m) __asm__("FUN_08230468");
int sMediaRm_MediaPlayerSetEventDestination_callDataCompFunc(void *gcf, struct SetEventDestination_req *req) __asm__("FUN_08230584");
int sMediaRm_MediaPlayerSetEventDestination_respDataDecompFunc(void *gcf, struct SendCommand_resp *resp) __asm__("FUN_082305e0");

extern const char str_sendCommand[] __asm__("s_08399fbc");
extern const char msg_initFailed[] __asm__("s_08399fcc");
extern const char msg_callFailed[] __asm__("s_0839a02c");
extern const char msg_timeout[] __asm__("s_0839a074");
extern const char msg_sendFailed[] __asm__("s_0839a0c0");
extern const char msg_composeBadGcf[] __asm__("s_0839a110");
extern const char msg_commandStrFailed[] __asm__("s_0839a168");
extern const char id_mediaCommand[] __asm__("s_0839a1d8");
extern const char msg_commandFailed[] __asm__("s_0839a1e8");
extern const char msg_decompBadGcf[] __asm__("s_0839a24c");
extern const char id_result[] __asm__("s_0839a2a8");
extern const char msg_resultFailed[] __asm__("s_0839a2b0");
extern const char msg_resultIdFailed[] __asm__("s_0839a31c");
extern const char str_setEventDestination[] __asm__("s_0839a388");
extern const char msg_sedInitFailed[] __asm__("s_0839a3a0");
extern const char msg_sedCallFailed[] __asm__("s_0839a408");
extern const char msg_sedTimeout[] __asm__("s_0839a460");
extern const char msg_sedSendFailed[] __asm__("s_0839a4b4");
extern const char msg_sedComposeBadGcf[] __asm__("s_0839a50c");
extern const char id_destination[] __asm__("s_0839a56c");
extern const char msg_destinationFailed[] __asm__("s_0839a578");
extern const char msg_sedDecompBadGcf[] __asm__("s_0839a5e4");
extern const char msg_sedResultFailed[] __asm__("s_0839a648");
extern const char msg_sedResultIdFailed[] __asm__("s_0839a6bc");

int MediaRm_MediaPlayerSendCommand_Call(struct MediaRm *m, int command)
{
    int ret = 0;
    int failed = 0;
    struct SysCallResp sc = {0};
    char name[64] = "";
    struct SendCommand_req req;
    struct SendCommand_resp resp;

    if (m != 0) {
        req.command = command;
        req.owner = m->owner;
        resp.result = 5;
        resp.owner = m->owner;
        StarRec_PAL_strcpy(name, m->name);
        StarRec_PAL_strcat(name, str_sendCommand);
        ret = SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req,
                                             sMediaRm_MediaPlayerSendCommand_callDataCompFunc, &resp,
                                             sMediaRm_MediaPlayerSendCommand_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
            switch (ret) {
            case 0:
                if (resp.result != 1) {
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

int sMediaRm_MediaPlayerSendCommand_callDataCompFunc(void *gcf, struct SendCommand_req *req)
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
    } else if (MediaRm_MediaPlayerCommandString(req->command, &s) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_commandStrFailed);
    } else if (GCFStruct_AppendIdentFV(gcf, id_mediaCommand, s) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_commandFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sMediaRm_MediaPlayerSendCommand_respDataDecompFunc(void *gcf, struct SendCommand_resp *resp)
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
    } else if (MediaRm_MediaPlayerResultID(ident, &resp->result) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int MediaRm_MediaPlayerSetEventDestination_Call(struct MediaRm *m)
{
    int ret = 0;
    int failed = 0;
    struct SysCallResp sc = {0};
    char name[64] = "";
    struct SetEventDestination_req req;
    struct SendCommand_resp resp;

    if (m != 0) {
        req.owner = m->owner;
        req.destination = m->router;
        resp.result = 5;
        resp.owner = m->owner;
        StarRec_PAL_strcpy(name, m->name);
        StarRec_PAL_strcat(name, str_setEventDestination);
        ret = SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req,
                                             sMediaRm_MediaPlayerSetEventDestination_callDataCompFunc, &resp,
                                             sMediaRm_MediaPlayerSetEventDestination_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(m->owner, msg_sedInitFailed);
        else {
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
            switch (ret) {
            case 0:
                if (resp.result != 1) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_sedCallFailed);
                }
                break;
            case 4:
                CDispatcher_SendError2Router(m->owner, msg_sedTimeout);
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_sedSendFailed);
            }
        }
    }
    if (ret != 0)
        failed = 1;
    return failed;
}

int sMediaRm_MediaPlayerSetEventDestination_callDataCompFunc(void *gcf, struct SetEventDestination_req *req)
{
    register int ret asm ("r8") = 0;

    if (req == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_sedComposeBadGcf);
    } else if (GCFStruct_AppendStringFV(gcf, id_destination, req->destination) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_destinationFailed);
    }
    return ret;
}

int sMediaRm_MediaPlayerSetEventDestination_respDataDecompFunc(void *gcf, struct SendCommand_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    int busy;

    asm ("" : "=r" (busy));

    if (resp == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_sedDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_sedResultFailed);
    } else if (MediaRm_MediaPlayerResultID(ident, &resp->result) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_sedResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
