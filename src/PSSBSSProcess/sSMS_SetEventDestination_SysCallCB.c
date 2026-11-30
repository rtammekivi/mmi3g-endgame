/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[0x10 - 0x04];
    void *eventMgr;
    char pad14[0x10c - 0x14];
    int availability;
};

struct SMS_events {
    const char *name[3];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int SMS_Common_SysCallResp(struct SMS *m, void *resp, const char *name, const char *value) __asm__("FUN_08097df0");
int SMS_Availability_Event(struct SMS *m, int value) __asm__("FUN_080960e4");

extern const struct SMS_events sms_events __asm__("d_082b1915+3");
extern const char str_systemError[] __asm__("s_082aec5c");
extern const char msg_noCall[] __asm__("s_082b1924");
extern const char msg_badType[] __asm__("s_082b1970");
extern const char msg_respFailed[] __asm__("s_082b19ac");
extern const char str_destination[] __asm__("s_082b1a08");
extern const char str_parameterError[] __asm__("s_082aea54");
extern const char msg_getString[] __asm__("s_082b1a14");
extern const char msg_badLength[] __asm__("s_082b1a68");
extern const char fmt_dereg[] __asm__("s_082b1ac0");
extern const char fmt_reg[] __asm__("s_082b1b28");
extern const char str_resultOk[] __asm__("s_082b1b8c");
extern const char str_result[] __asm__("s_082aed98");
extern const char msg_sendFailed[] __asm__("s_082b1b9c");

int sSMS_SetEventDestination_SysCallCB(struct SMS *m, int *call) __asm__("FUN_080999e0");

int sSMS_SetEventDestination_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    const char *result = str_systemError;
    void *resp = 0;
    const char *dest = 0;
    struct SMS_events ev = sms_events;
    char buf[128];
    unsigned int i;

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
        } else {
            for (i = 0; i < 3; i++) {
                if (EventMgr_DeRegisterEvent(m->eventMgr, ev.name[i], dest) != 0) {
                    ret = 1;
                    StarRec_PAL_sprintf(buf, fmt_dereg, ev.name[i]);
                    CDispatcher_SendError2Router(m->owner, buf);
                    break;
                }
                if (EventMgr_RegisterEvent(m->eventMgr, ev.name[i], dest) != 0) {
                    ret = 1;
                    StarRec_PAL_sprintf(buf, fmt_reg, ev.name[i]);
                    CDispatcher_SendError2Router(m->owner, buf);
                    break;
                }
            }
        }
        if (ret == 0)
            result = str_resultOk;
        if (SMS_Common_SysCallResp(m, resp, str_result, result) == 1) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
        if (ret == 0)
            SMS_Availability_Event(m, m->availability);
        ret = 0;
    }
    return ret;
}
