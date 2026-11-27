/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[4];
    int closing;
    void *mutex;
    char pad10[0x20 - 0x10];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int MediaCtrl_SendGCFResp(struct MediaCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_081fbbc4");

extern const char str_mediaCtrlError[] __asm__("s_08388f14");
extern const char str_result[] __asm__("s_08388f0c");
extern const char msg_noCall[] __asm__("s_0838a0ac");
extern const char msg_badType[] __asm__("s_0838a100");
extern const char msg_respFailed[] __asm__("s_0838a144");
extern const char msg_mutexWait[] __asm__("s_0838a1a4");
extern const char msg_mutexSignal[] __asm__("s_0838a200");
extern const char str_destination[] __asm__("s_0838a248");
extern const char str_mediaCtrlAborted[] __asm__("s_0838a254");
extern const char msg_getString[] __asm__("s_0838a268");
extern const char msg_badLength[] __asm__("s_0838a2c0");
extern const char str_mediaConnected[] __asm__("s_0838a320");
extern const char msg_deregConnected[] __asm__("s_0838a33c");
extern const char msg_regConnected[] __asm__("s_0838a3c0");
extern const char str_mediaDisconnected[] __asm__("s_0838a440");
extern const char msg_deregDisconnected[] __asm__("s_0838a460");
extern const char msg_regDisconnected[] __asm__("s_0838a4e8");
extern const char str_mediaCtrlOk[] __asm__("s_0838a56c");
extern const char msg_sendFailed[] __asm__("s_0838a57c");

int sMCtrl_SysCallSetEventDestinationCallback(struct MediaCtrl *m, int *call) __asm__("FUN_081fc96c");

int sMCtrl_SysCallSetEventDestinationCallback(struct MediaCtrl *m, int *call)
{
    int ret = 0;
    int closing = 0;
    const char *result = str_mediaCtrlError;
    void *resp = 0;
    const char *dest = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (*call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (StarRec_PAL_MutexWait(m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mutexWait);
        } else {
            closing = m->closing;
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mutexSignal);
            }
        }
        if (closing != 0)
            ret = 1;
        else if (GCFStruct_GetString(call, str_destination, &dest) != 0) {
            ret = 1;
            result = str_mediaCtrlAborted;
            CDispatcher_SendError2Router(m->owner, msg_getString);
        } else if (StarRec_PAL_strlen(dest) == 0) {
            ret = 1;
            result = str_mediaCtrlAborted;
            CDispatcher_SendError2Router(m->owner, msg_badLength);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_mediaConnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregConnected);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_mediaConnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regConnected);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_mediaDisconnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregDisconnected);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_mediaDisconnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regDisconnected);
        } else
            result = str_mediaCtrlOk;
        if (MediaCtrl_SendGCFResp(m, resp, str_result, result) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
