/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ModemChat {
    char *script;
    char *pos;
    void *thread;
    char padc[0x18 - 0xc];
    int running;
};

struct Modem {
    void *owner;
    char pad4[0xd4 - 4];
    void *resp;
    char padd8[0xe4 - 0xd8];
    struct ModemChat chat;
};

int sChat_Run(struct Modem *m) __asm__("FUN_0816584c");
char *sModem_StrDup(const char *s) __asm__("FUN_08165cb0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int Modem_ResultToString(int result, const char **str) __asm__("FUN_081665d0");
int Modem_Common_SysCallResp(struct Modem *m, void *resp, const char *name, const char *value) __asm__("FUN_081650b8");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char *const chat_hangup __asm__("d_083a0907+0x11d59");
extern const char *const chat_reset __asm__("d_083a0907+0x11d5d");
extern const char str_result[] __asm__("s_083530c8");
extern const char msg_sendFailed[] __asm__("s_083537f8");

void *sModem_ChatThread(struct Modem *m) __asm__("FUN_08165d00");

void *sModem_ChatThread(struct Modem *m)
{
    struct ModemChat *c = &m->chat;
    const char *result;
    int rc;

    rc = sChat_Run(m);
    result = 0;
    if (rc == 6) {
        if (c->script != 0)
            internStarRec_PAL_free(c->script);
        c->script = c->pos = sModem_StrDup(chat_reset);
        if (sChat_Run(m) != 1) {
            if (c->script != 0)
                internStarRec_PAL_free(c->script);
            rc = 5;
            c->script = sModem_StrDup(chat_hangup);
            sChat_Run(m);
        }
    }
    Modem_ResultToString(rc, &result);
    if (Modem_Common_SysCallResp(m, m->resp, str_result, result) != 0) {
        GCFStruct_FreeGCFStruct(m->resp);
        CDispatcher_SendError2Router(m->owner, msg_sendFailed);
    }
    m->resp = 0;
    if (c->script != 0) {
        internStarRec_PAL_free(c->script);
        c->script = 0;
    }
    return 0;
}
