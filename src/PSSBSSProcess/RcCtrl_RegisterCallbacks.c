/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcDisp {
    void *dispatcher;
    const char *src;
};

struct RcCtrl {
    void *owner;
    struct RcDisp *disp;
};

struct RcCallCb {
    const char *msg;
    const char *a;
    const char *b;
    void (*call)(void);
    void (*abrt)(void);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_AddCtrlMsgListener(void *owner, void *dispatcher, int msg, void (*cb)(void), void *ctx) __asm__("FUN_0804808c");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx) __asm__("FUN_08048e54");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_080473a4");
void RcCtrl_CtrlCallback(void) __asm__("FUN_08103b20");
void RcCtrl_RespCallback(void) __asm__("FUN_08103694");
void RcCtrl_EvntCallback(void) __asm__("FUN_08103314");
int RcCtrl_RegisterCallbacks(struct RcCtrl *rc) __asm__("FUN_08102cac");

extern const struct RcCallCb rcCallCbs[] __asm__("d_082f3844");
extern const char msg_rcCtrl[] __asm__("s_082f1424");
extern const char msg_rcResp[] __asm__("s_082f146c");
extern const char msg_rcCall[] __asm__("s_082f14b4");
extern const char msg_rcAbrt[] __asm__("s_082f14fc");
extern const char msg_rcEvnt[] __asm__("s_082f1544");

int RcCtrl_RegisterCallbacks(struct RcCtrl *rc)
{
    int failed = 0;
    const struct RcCallCb *cb;

    if (rc == 0) {
        failed = 1;
    } else {
        if (CDispatcher_AddCtrlMsgListener(rc->owner, rc->disp->dispatcher, 12, RcCtrl_CtrlCallback, rc) != 0) {
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_rcCtrl);
        }
        if (CDispatcher_AddRespMsgListenerSrc(rc->owner, rc->disp->dispatcher, rc->disp->src, RcCtrl_RespCallback, rc) != 0) {
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_rcResp);
        }
        cb = rcCallCbs;
        if (cb->msg != 0 && !failed)
            do {
                if (CDispatcher_AddCallMsgListener(rc->owner, rc->disp->dispatcher, cb->msg, cb->a, cb->b, cb->call, rc) != 0) {
                    failed = 1;
                    CDispatcher_SendError2Router(rc->owner, msg_rcCall);
                } else if (CDispatcher_AddAbrtMsgListener(rc->owner, rc->disp->dispatcher, cb->msg, cb->abrt, rc) != 0) {
                    failed = 1;
                    CDispatcher_SendError2Router(rc->owner, msg_rcAbrt);
                } else
                    cb++;
            } while (cb->msg != 0 && !failed);
        if (CDispatcher_AddEvntMsgListener(rc->owner, rc->disp->dispatcher, rc->disp->src, RcCtrl_EvntCallback, rc) != 0) {
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_rcEvnt);
        }
    }
    return failed;
}
