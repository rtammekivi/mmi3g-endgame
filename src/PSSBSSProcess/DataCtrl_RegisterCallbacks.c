/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl_disp {
    void *dispatcher;
    const char *name;
};

struct DataCtrl {
    void *owner;
    struct DataCtrl_disp *disp;
};

struct DataCtrl_cb {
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

void sDataCtrl_Ctrl_ResetCB(void) __asm__("FUN_080612a8");
void sDataCtrl_Common_RespCB(void) __asm__("FUN_08061084");
void sDataCtrl_Common_EvntCB(void) __asm__("FUN_08060fb4");

extern const struct DataCtrl_cb DataCtrl_callbacks[] __asm__("d_08262b54");

extern const char msg_ctrlFailed[] __asm__("s_08261710");
extern const char msg_callFailed[] __asm__("s_08261758");
extern const char msg_abrtFailed[] __asm__("s_082617a0");
extern const char msg_respFailed[] __asm__("s_082617e8");
extern const char msg_evntFailed[] __asm__("s_08261834");

int DataCtrl_RegisterCallbacks(struct DataCtrl *m) __asm__("FUN_08060c94");

int DataCtrl_RegisterCallbacks(struct DataCtrl *m)
{
    int fail = 0;
    const struct DataCtrl_cb *cb;

    if (m == 0)
        fail = 1;
    else {
        if (CDispatcher_AddCtrlMsgListener(m->owner, m->disp->dispatcher, 12, sDataCtrl_Ctrl_ResetCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
        }
        cb = DataCtrl_callbacks;
        if (cb->msg != 0 && !fail)
            do {
                if (CDispatcher_AddCallMsgListener(m->owner, m->disp->dispatcher, cb->msg, cb->a, cb->b, cb->call, m) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                } else if (CDispatcher_AddAbrtMsgListener(m->owner, m->disp->dispatcher, cb->msg, cb->abrt, m) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_abrtFailed);
                } else
                    cb++;
            } while (cb->msg != 0 && !fail);
        if (CDispatcher_AddRespMsgListenerSrc(m->owner, m->disp->dispatcher, m->disp->name, sDataCtrl_Common_RespCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_respFailed);
        }
        if (CDispatcher_AddEvntMsgListener(m->owner, m->disp->dispatcher, m->disp->name, sDataCtrl_Common_EvntCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_evntFailed);
        }
    }
    return fail;
}
