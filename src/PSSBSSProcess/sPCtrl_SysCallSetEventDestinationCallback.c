/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
    char pad4[8];
    int closing;
    void *mutex;
    char pad14[0x24 - 0x14];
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
int PCtrl_SendGCFResp(struct PCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08149a3c");

extern const char str_phoneCtrlError[] __asm__("s_083437ec");
extern const char str_result[] __asm__("s_083437e4");
extern const char msg_noCall[] __asm__("s_08345784");
extern const char msg_badType[] __asm__("s_083457d8");
extern const char msg_respFailed[] __asm__("s_0834581c");
extern const char msg_mutexWait[] __asm__("s_0834587c");
extern const char msg_mutexSignal[] __asm__("s_083458d8");
extern const char str_destination[] __asm__("s_08345920");
extern const char str_phoneCtrlAborted[] __asm__("s_08345928");
extern const char msg_getString[] __asm__("s_0834593c");
extern const char msg_badLength[] __asm__("s_08345994");
extern const char str_phoneConnected[] __asm__("s_083459ec");
extern const char msg_deregConnected[] __asm__("s_08345a08");
extern const char msg_regConnected[] __asm__("s_08345a8c");
extern const char str_phoneDisconnected[] __asm__("s_08345b0c");
extern const char msg_deregDisconnected[] __asm__("s_08345b2c");
extern const char msg_regDisconnected[] __asm__("s_08345bb4");
extern const char str_phoneCtrlOk[] __asm__("s_08345c38");
extern const char msg_sendFailed[] __asm__("s_08345c48");

int sPCtrl_SysCallSetEventDestinationCallback(struct PCtrl *m, int *call) __asm__("FUN_0814b0b8");

int sPCtrl_SysCallSetEventDestinationCallback(struct PCtrl *m, int *call)
{
    int ret = 0;
    int closing = 0;
    const char *result = str_phoneCtrlError;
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
            result = str_phoneCtrlAborted;
            CDispatcher_SendError2Router(m->owner, msg_getString);
        } else if (StarRec_PAL_strlen(dest) == 0) {
            ret = 1;
            result = str_phoneCtrlAborted;
            CDispatcher_SendError2Router(m->owner, msg_badLength);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_phoneConnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregConnected);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_phoneConnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regConnected);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_phoneDisconnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregDisconnected);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_phoneDisconnected, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regDisconnected);
        } else
            result = str_phoneCtrlOk;
        if (PCtrl_SendGCFResp(m, resp, str_result, result) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
