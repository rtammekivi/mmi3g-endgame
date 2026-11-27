/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Modem {
    void *owner;
    char pad4[0xd4 - 4];
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int Modem_Common_SysCallResp(struct Modem *m, void *resp, const char *name, const char *value) __asm__("FUN_081650b8");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *sModem_StrDup(const char *s) __asm__("FUN_08165cb0");
int sModem_ChatStart(struct Modem *m, char *script) __asm__("FUN_08165de4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char *const chat_hangup __asm__("d_083a0907+0x11d59");
extern const char str_systemError[] __asm__("s_08352f00");
extern const char msg_noCall[] __asm__("s_0835385c");
extern const char msg_badType[] __asm__("s_0835389c");
extern const char msg_respFailed[] __asm__("s_083538cc");
extern const char str_notAllowed[] __asm__("s_0835391c");
extern const char msg_busy[] __asm__("s_08353938");
extern const char str_result[] __asm__("s_083530c8");
extern const char msg_sendFailed[] __asm__("s_08353958");

int sModem_EndDC_SysCallCB(struct Modem *m, int *call) __asm__("FUN_08165e78");

int sModem_EndDC_SysCallCB(struct Modem *m, int *call)
{
    struct Modem *p = m;
    int ret = 0;
    void *resp = 0;
    const char *result = str_systemError;
    char *script;
    const char *s;
    int fail;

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
    } else if (m->resp != 0) {
        result = str_notAllowed;
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_busy);
    }
    if (ret == 1) {
        if (Modem_Common_SysCallResp(p, resp, str_result, result) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    } else {
        fail = 0;
        p->resp = resp;
        s = chat_hangup;
        StarRec_PAL_strlen(s);
        script = sModem_StrDup(s);
        if (script == 0)
            fail = 1;
        else if (sModem_ChatStart(p, script) != 0) {
            internStarRec_PAL_free(script);
            fail = 1;
        }
        if (fail != 0) {
            if (Modem_Common_SysCallResp(p, resp, str_result, str_systemError) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(p->owner, msg_sendFailed);
            }
            p->resp = 0;
        }
    }
    return 0;
}
