/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Modem {
    void *owner;
    char pad4[0x54 - 4];
    char opened;
    char pad55[0x94 - 0x55];
    char started;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int Modem_Common_SysCallResp(struct Modem *m, void *resp, const char *name, const char *value) __asm__("FUN_081650b8");

extern const char str_parameterError[] __asm__("s_0835311c");
extern const char msg_noCall[] __asm__("s_0835313c");
extern const char msg_badType[] __asm__("s_0835317c");
extern const char msg_respFailed[] __asm__("s_083531ac");
extern const char str_ok[] __asm__("s_083530b8");
extern const char str_result[] __asm__("s_083530c8");
extern const char msg_sendFailed[] __asm__("s_083531f8");

int sModem_Close_SysCallCB(struct Modem *m, int *call) __asm__("FUN_081652dc");

int sModem_Close_SysCallCB(struct Modem *m, int *call)
{
    struct Modem *p = m;
    int ret = 0;
    void *resp = 0;
    const char *result = str_parameterError;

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
    }
    if (ret != 1)
        result = str_ok;
    if (Modem_Common_SysCallResp(p, resp, str_result, result) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(p->owner, msg_sendFailed);
    }
    p->started = 0;
    p->opened = 0;
    return ret;
}
