/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad04[0x10 - 0x04];
    void *eventMgr;
    char pad14[0xb4 - 0x14];
    int availability;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int Phonebook_Common_SysCallResp(struct Phonebook *m, void *resp, const char *name, const char *value) __asm__("FUN_0805cb18");
int PB_Availability_EventV2(struct Phonebook *m, int value) __asm__("FUN_080595a4");

extern const char str_systemError[] __asm__("s_0825a404");
extern const char msg_noCall[] __asm__("s_0825c8dc");
extern const char msg_badType[] __asm__("s_0825c92c");
extern const char msg_respFailed[] __asm__("s_0825c970");
extern const char str_destination[] __asm__("s_08259cbc");
extern const char str_parameterError[] __asm__("s_0825a158");
extern const char msg_getString[] __asm__("s_0825c9d0");
extern const char msg_badLength[] __asm__("s_0825ca28");
extern const char str_evAvail[] __asm__("s_0825ca84");
extern const char msg_deregAvail[] __asm__("s_0825ca94");
extern const char str_evEntries[] __asm__("s_0825cb0c");
extern const char msg_deregEntries[] __asm__("s_0825cb24");
extern const char msg_regAvail[] __asm__("s_0825cba4");
extern const char msg_regEntries[] __asm__("s_0825cc1c");
extern const char str_resultOk[] __asm__("s_0825cc9c");
extern const char str_result[] __asm__("s_0825a4b4");
extern const char msg_sendFailed[] __asm__("s_0825ccac");

int sPhonebook_SetEventDestination_SysCallCB(struct Phonebook *m, int *call) __asm__("FUN_0805e298");

int sPhonebook_SetEventDestination_SysCallCB(struct Phonebook *m, int *call)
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
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evEntries, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregEntries);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evAvail, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regAvail);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evEntries, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regEntries);
        } else
            result = str_resultOk;
        if (Phonebook_Common_SysCallResp(m, resp, str_result, result) == 1) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
        if (ret == 0)
            PB_Availability_EventV2(m, m->availability);
        ret = 0;
    }
    return ret;
}
