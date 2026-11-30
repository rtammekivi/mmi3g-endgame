/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad04[0x10 - 0x04];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int VCardDyn_Common_SysCallResp(struct VCardDyn *m, void *resp, const char *name, const char *value)
    __asm__("FUN_080a0cc8");

extern const char str_systemError[] __asm__("s_082bd324");
extern const char msg_noCall[] __asm__("s_082be384");
extern const char msg_badType[] __asm__("s_082be3cc");
extern const char msg_respFailed[] __asm__("s_082be408");
extern const char str_destination[] __asm__("s_082be460");
extern const char msg_getString[] __asm__("s_082be46c");
extern const char str_parameterError[] __asm__("s_082bd19c");
extern const char msg_badLength[] __asm__("s_082be4c8");
extern const char str_evReceived[] __asm__("s_082be51c");
extern const char msg_deregReceived[] __asm__("s_082be52c");
extern const char msg_regReceived[] __asm__("s_082be59c");
extern const char str_evImport[] __asm__("s_082be608");
extern const char msg_deregImport[] __asm__("s_082be620");
extern const char msg_regImport[] __asm__("s_082be698");
extern const char str_evSent[] __asm__("s_082be70c");
extern const char msg_deregSent[] __asm__("s_082be718");
extern const char msg_regSent[] __asm__("s_082be784");
extern const char str_resultOk[] __asm__("s_082be7ec");
extern const char str_result[] __asm__("s_082bd3d4");
extern const char msg_sendFailed[] __asm__("s_082be7fc");

int sVCardDyn_SetEventDest_SysCallCB(struct VCardDyn *m, int *call) __asm__("FUN_080a16f8");

int sVCardDyn_SetEventDest_SysCallCB(struct VCardDyn *m, int *call)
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
            CDispatcher_SendError2Router(m->owner, msg_getString);
        } else if (StarRec_PAL_strlen(dest) == 0) {
            ret = 1;
            result = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_badLength);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evReceived, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregReceived);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evReceived, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regReceived);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evImport, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregImport);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evImport, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regImport);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evSent, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregSent);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evSent, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regSent);
        } else
            result = str_resultOk;
        if (VCardDyn_Common_SysCallResp(m, resp, str_result, result) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
