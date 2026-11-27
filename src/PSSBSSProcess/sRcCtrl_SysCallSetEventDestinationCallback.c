/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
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
int RcCtrl_SendGCFResp(struct RcCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08102de0");

extern const char str_rcCtrlError[] __asm__("s_082f1864");
extern const char str_result[] __asm__("s_082f185c");
extern const char msg_noCall[] __asm__("s_082f3218");
extern const char msg_badType[] __asm__("s_082f326c");
extern const char msg_respFailed[] __asm__("s_082f32b0");
extern const char msg_mutexWait[] __asm__("s_082f3314");
extern const char msg_mutexSignal[] __asm__("s_082f3370");
extern const char str_destination[] __asm__("s_082f33b4");
extern const char str_rcCtrlAborted[] __asm__("s_082f33c0");
extern const char msg_getString[] __asm__("s_082f33d0");
extern const char msg_badLength[] __asm__("s_082f342c");
extern const char str_rcConnected[] __asm__("s_082f348c");
extern const char msg_deregConnected[] __asm__("s_082f34a0");
extern const char msg_regConnected[] __asm__("s_082f3520");
extern const char str_rcDisconnected[] __asm__("s_082f359c");
extern const char msg_deregDisconnected[] __asm__("s_082f35b4");
extern const char msg_regDisconnected[] __asm__("s_082f3634");
extern const char str_rcCtrlOk[] __asm__("s_082f36b4");
extern const char msg_sendFailed[] __asm__("s_082f36c0");

int sRcCtrl_SysCallSetEventDestinationCallback(struct RcCtrl *m, int *call) __asm__("FUN_08104318");

int sRcCtrl_SysCallSetEventDestinationCallback(struct RcCtrl *m, int *call)
{
    int ret = 0;
    int closing = 0;
    const char *result = str_rcCtrlError;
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
            result = str_rcCtrlAborted;
            CDispatcher_SendError2Router(m->owner, msg_getString);
        } else if (StarRec_PAL_strlen(dest) == 0) {
            ret = 1;
            result = str_rcCtrlAborted;
            CDispatcher_SendError2Router(m->owner, msg_badLength);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_rcConnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregConnected);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_rcConnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regConnected);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_rcDisconnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregDisconnected);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_rcDisconnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regDisconnected);
        } else
            result = str_rcCtrlOk;
        if (RcCtrl_SendGCFResp(m, resp, str_result, result) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
