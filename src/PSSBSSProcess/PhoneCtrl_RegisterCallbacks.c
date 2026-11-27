/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    void **dispatcher;
};

struct PhoneCtrl_cb {
    const char *msg;
    const char *a;
    const char *b;
    void (*call)(void);
    void (*abrt)(void);
};

int CDispatcher_AddCtrlMsgListener(void *owner, void *dispatcher, int msg, void (*cb)(void), void *ctx) __asm__("FUN_0804808c");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx) __asm__("FUN_08048e54");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_080473a4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

void sPCtrl_CtrlResetCallback(void) __asm__("FUN_0814a1a8");
void sPCtrl_RespCommonCallback(void) __asm__("FUN_08149f9c");
void sPCtrl_EvntCommonCallback(void) __asm__("FUN_08149c24");

extern struct PhoneCtrl_cb PhoneCtrl_callbacks[] __asm__("d_08346bc9+3");

extern const char msg_ctrlFailed[] __asm__("s_083433b0");
extern const char msg_respFailed[] __asm__("s_083433f8");
extern const char msg_callFailed[] __asm__("s_08343444");
extern const char msg_abrtFailed[] __asm__("s_0834348c");
extern const char msg_evntFailed[] __asm__("s_083434d4");

int PhoneCtrl_RegisterCallbacks(struct PhoneCtrl *c) __asm__("FUN_08149908");

int PhoneCtrl_RegisterCallbacks(struct PhoneCtrl *c)
{
    int fail = 0;
    struct PhoneCtrl_cb *cb;

    if (c == 0) {
        fail = 1;
        goto out;
    }
    if (CDispatcher_AddCtrlMsgListener(c->owner, *c->dispatcher, 12, sPCtrl_CtrlResetCallback, c) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(c->owner, msg_ctrlFailed);
    }
    if (CDispatcher_AddRespMsgListenerSrc(c->owner, c->dispatcher[0], c->dispatcher[1], sPCtrl_RespCommonCallback, c) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(c->owner, msg_respFailed);
    }
    cb = PhoneCtrl_callbacks;
    if (cb->msg != 0 && !fail) do {
        if (CDispatcher_AddCallMsgListener(c->owner, *c->dispatcher, cb->msg, cb->a, cb->b, cb->call, c) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(c->owner, msg_callFailed);
        } else if (CDispatcher_AddAbrtMsgListener(c->owner, *c->dispatcher, cb->msg, cb->abrt, c) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(c->owner, msg_abrtFailed);
        } else
            cb++;
    } while (cb->msg != 0 && !fail);
    if (CDispatcher_AddEvntMsgListener(c->owner, c->dispatcher[0], c->dispatcher[1], sPCtrl_EvntCommonCallback, c) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(c->owner, msg_evntFailed);
    }
out:
    return fail;
}
