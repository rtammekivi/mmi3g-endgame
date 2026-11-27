/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
    char pad4[0x28 - 4];
    void *readMutex;
    char pad2c[0x90 - 0x2c];
    void *nad;
    char pad94[0x180 - 0x94];
    int status;
    char pad184[0x18c - 0x184];
    unsigned int powerState;
    int reqPowerState;
    int delay1;
    int delay2;
    int timer1;
    int timer2;
    char pad1a4[0x7fc - 0x1a4];
    void *eventMgr;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_NADWakeup(void *nad) __asm__("FUN_08047708");
int StarRec_PAL_NADGetPowerState(void *nad) __asm__("FUN_08047468");
int StarRec_PAL_NADEnableOutputs(void *nad, int enable) __asm__("FUN_0804775c");
int EventMgr_Send(void *mgr, const char *name, const void *data, void *composeFunc) __asm__("FUN_080483b8");
void sNetAccess_PhonePower_eventDataComposeFunc(void) __asm__("FUN_08151b34");
int sNetAccess_resetNAD(struct NetAccess *n, unsigned int delay) __asm__("FUN_0814bb9c");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_08348a58");
extern const char msg_badType[] __asm__("s_08348a88");
extern const char msg_respFailed[] __asm__("s_08348ac0");
extern const char str_powerState[] __asm__("s_08348a10");
extern const char msg_getIdentifier[] __asm__("s_08348b04");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char msg_mutexWait[] __asm__("s_08348b4c");
extern const char str_on[] __asm__("d_08347905+3");
extern const char msg_stillOff[] __asm__("s_08348b8c");
extern const char msg_enableOutputs[] __asm__("s_08348bd0");
extern const char msg_startDelay[] __asm__("s_08348c24");
extern const char str_evPhonePower[] __asm__("s_083482b0");
extern const char str_check[] __asm__("s_083478ec");
extern const char msg_eventSend[] __asm__("s_08348c6c");
extern const char msg_wakeupError[] __asm__("s_08348ca4");
extern const char msg_alreadyOn[] __asm__("s_08348cec");
extern const char msg_willSwitchOn[] __asm__("s_08348d24");
extern const char str_off[] __asm__("d_083478f2+2");
extern const char str_resultSystemError[] __asm__("s_08347c30");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char msg_mutexSignal[] __asm__("s_08348d6c");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_08348db0");

int sNetAccess_SetPowerCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814d490");

int sNetAccess_SetPowerCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    int state = 1;
    const char *result = str_resultOk;
    void *resp;
    const char *value = 0;
    int rc;

    resp = 0;
    if (h == 0)
        err = 1;
    else {
        n = h;
        if (call == 0) {
            CDispatcher_SendError2Router(n->owner, msg_invalidMsg);
            err = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(n->owner, msg_badType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
                err = 1;
            } else if (GCFStruct_GetIdentifier(call, str_powerState, &value) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_getIdentifier);
                result = str_resultParamError;
            } else if (StarRec_PAL_MutexWait(n->readMutex) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                err = 1;
            } else {
                if (StarRec_PAL_strcmp(value, str_on) == 0) {
                    if (n->reqPowerState != 4)
                        n->reqPowerState = 4;
                    if (n->powerState == 1 || n->powerState == 2 || (n->powerState == 0 && n->status != 1)) {
                        if (StarRec_PAL_NADWakeup(n->nad) == 0) {
                            if ((state = StarRec_PAL_NADGetPowerState(n->nad)) == 1) {
                                CDispatcher_SendInfo2Router(n->owner, msg_stillOff);
                                if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                                    CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                                CDispatcher_SendInfo2Router(n->owner, msg_startDelay);
                                n->timer2 = n->delay2;
                                n->timer1 = n->delay1;
                                if (n->status != 7)
                                    n->status = 7;
                                if (n->powerState != 1) {
                                    n->powerState = state;
                                    rc = EventMgr_Send(n->eventMgr, str_evPhonePower, str_check, sNetAccess_PhonePower_eventDataComposeFunc);
                                    if (rc != 0 && rc != 3) {
                                        CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                        err = 1;
                                    }
                                }
                                result = str_resultSystemError;
                            } else {
                                n->powerState = 3;
                                if (n->timer2 > 0)
                                    n->timer2 = n->delay2;
                            }
                        } else {
                            CDispatcher_SendInfo2Router(n->owner, msg_wakeupError);
                            result = str_resultSystemError;
                        }
                    } else if (n->powerState == 3)
                        CDispatcher_SendInfo2Router(n->owner, msg_alreadyOn);
                    else if (n->powerState == 6)
                        CDispatcher_SendInfo2Router(n->owner, msg_willSwitchOn);
                    else
                        result = str_resultNotAllowed;
                } else if (StarRec_PAL_strcmp(value, str_off) == 0) {
                    if (n->powerState == 4) {
                        if (sNetAccess_resetNAD(n, 10) != 0)
                            result = str_resultSystemError;
                    } else
                        result = str_resultNotAllowed;
                } else
                    result = str_resultParamError;
                if (StarRec_PAL_MutexSignal(n->readMutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                    err = 1;
                }
            }
            if (err == 0) {
                if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                }
            }
            if (err != 0 && resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
