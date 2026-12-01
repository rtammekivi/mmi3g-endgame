/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    void **dispatcher;
};

struct MediaCtrl_cb {
    int msg;
    int a;
    int b;
    int c;
    int abrt;
};

int CDispatcher_AddCtrlMsgListener(void *owner, void *dispatcher, int msg, void (*cb)(void), void *ctx) __asm__("FUN_0804808c");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, void *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, int msg, int a, int b, int c, void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, int msg, int a, void *ctx) __asm__("FUN_08048e54");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, void *src, void (*cb)(void), void *ctx) __asm__("FUN_080473a4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

void MediaCtrl_onCtrl(void) __asm__("FUN_081fc330");
void MediaCtrl_onResp(void) __asm__("FUN_081fc124");
void MediaCtrl_onEvnt(void) __asm__("FUN_081fbdac");

extern struct MediaCtrl_cb MediaCtrl_callbacks[] __asm__("d_0838a9b8");

extern const char msg_ctrlFailed[] __asm__("s_08388ac0");
extern const char msg_respFailed[] __asm__("s_08388b08");
extern const char msg_callFailed[] __asm__("s_08388b54");
extern const char msg_abrtFailed[] __asm__("s_08388b9c");
extern const char msg_evntFailed[] __asm__("s_08388be4");

int MediaCtrl_RegisterCallbacks(struct MediaCtrl *m) __asm__("FUN_081fba90");

int MediaCtrl_RegisterCallbacks(struct MediaCtrl *m)
{
    int fail = 0;
    struct MediaCtrl_cb *cb;

    if (m == 0) {
        fail = 1;
        goto out;
    }
    if (CDispatcher_AddCtrlMsgListener(m->owner, *m->dispatcher, 12, MediaCtrl_onCtrl, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
    }
    if (CDispatcher_AddRespMsgListenerSrc(m->owner, m->dispatcher[0], m->dispatcher[1], MediaCtrl_onResp, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    }
    cb = MediaCtrl_callbacks;
    if ((cb->msg != 0) & !fail) do {
        if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, cb->msg, cb->a, cb->b, cb->c, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_callFailed);
        } else if (CDispatcher_AddAbrtMsgListener(m->owner, *m->dispatcher, cb->msg, cb->abrt, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_abrtFailed);
        } else
            cb++;
    } while ((cb->msg != 0) & !fail);
    if (CDispatcher_AddEvntMsgListener(m->owner, m->dispatcher[0], m->dispatcher[1], MediaCtrl_onEvnt, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_evntFailed);
    }
out:
    return fail;
}
