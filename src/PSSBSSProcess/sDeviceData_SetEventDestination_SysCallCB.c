/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad04[0x14 - 0x04];
    void *eventMgr;
    char pad18[0x7c - 0x18];
    int availability;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int DeviceData_Common_SysCallResp(struct DeviceData *m, void *resp, const char *name, const char *value)
    __asm__("FUN_0808a3b8");
int DD_Availability_EventV2(struct DeviceData *m, int value) __asm__("FUN_08084b54");

extern const char str_systemError[] __asm__("s_0829bce8");
extern const char msg_noCall[] __asm__("s_0829d50c");
extern const char msg_badType[] __asm__("s_0829d560");
extern const char msg_respFailed[] __asm__("s_0829d5a4");
extern const char str_destination[] __asm__("s_0829adf4");
extern const char str_parameterError[] __asm__("s_0829ba40");
extern const char msg_getString[] __asm__("s_0829d604");
extern const char msg_badLength[] __asm__("s_0829d660");
extern const char str_evAvail[] __asm__("s_0829d6c0");
extern const char msg_deregAvail[] __asm__("s_0829d6d0");
extern const char msg_regAvail[] __asm__("s_0829d748");
extern const char str_evEntries[] __asm__("s_0829d7c0");
extern const char msg_deregEntries[] __asm__("s_0829d7d8");
extern const char msg_regEntries[] __asm__("s_0829d858");
extern const char str_evCallStack[] __asm__("s_0829d8d4");
extern const char msg_deregCallStack[] __asm__("s_0829d8f0");
extern const char msg_regCallStack[] __asm__("s_0829d974");
extern const char str_evAuth[] __asm__("s_0829d9f4");
extern const char msg_deregAuth[] __asm__("s_0829da10");
extern const char msg_regAuth[] __asm__("s_0829da94");
extern const char str_resultOk[] __asm__("s_0829db18");
extern const char str_result[] __asm__("s_0829bd9c");
extern const char msg_sendFailed[] __asm__("s_0829db28");

int sDeviceData_SetEventDestination_SysCallCB(struct DeviceData *m, int *call) __asm__("FUN_0808b308");

int sDeviceData_SetEventDestination_SysCallCB(struct DeviceData *m, int *call)
{
    int ret = 0;
    const char *result = str_systemError;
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
        if (GCFStruct_GetString(call, str_destination, &dest) != 0) {
            ret = 1;
            result = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_getString);
        } else if (StarRec_PAL_strlen(dest) == 0) {
            ret = 1;
            result = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_badLength);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evAvail, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregAvail);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evAvail, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regAvail);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evEntries, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregEntries);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evEntries, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regEntries);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evCallStack, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregCallStack);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evCallStack, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regCallStack);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evAuth, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregAuth);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evAuth, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regAuth);
        } else
            result = str_resultOk;
        if (DeviceData_Common_SysCallResp(m, resp, str_result, result) == 1) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
        if (ret == 0)
            DD_Availability_EventV2(m, m->availability);
        ret = 0;
    }
    return ret;
}
