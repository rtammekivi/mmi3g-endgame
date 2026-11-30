/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x14 - 0x04];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char str_systemError[] __asm__("s_082481f0");
extern const char msg_noCall[] __asm__("s_082488e0");
extern const char msg_badType[] __asm__("s_08248928");
extern const char msg_respFailed[] __asm__("s_08248960");
extern const char str_destination[] __asm__("s_082489b4");
extern const char msg_getString[] __asm__("s_082489c0");
extern const char str_parameterError[] __asm__("s_0824806c");
extern const char msg_badLength[] __asm__("s_08248a18");
extern const char str_evRecvStatus[] __asm__("s_08248a6c");
extern const char msg_dereg[] __asm__("s_08248a80");
extern const char msg_reg[] __asm__("s_08248af0");
extern const char str_resultOk[] __asm__("s_08248b5c");
extern const char str_result[] __asm__("s_08248298");
extern const char msg_sendFailed[] __asm__("s_08248b6c");

int sVCard_SetEventDest_SysCallCB(struct VCard *m, int *call) __asm__("FUN_0805075c");

int sVCard_SetEventDest_SysCallCB(struct VCard *m, int *call)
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
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evRecvStatus, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_dereg);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evRecvStatus, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_reg);
        } else
            result = str_resultOk;
        if (VCard_Common_SysCallResp(m, resp, str_result, result) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
