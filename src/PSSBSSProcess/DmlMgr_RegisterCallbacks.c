/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlMgr_disp {
    void *dispatcher;
    const char *name;
};

struct DmlMgr {
    void *owner;
    struct DmlMgr_disp *disp;
};

struct DmlMgr_callCb {
    const char *msg;
    const char *a;
    const char *b;
    void (*call)(void);
};

struct DmlMgr_abrtCb {
    const char *msg;
    void (*abrt)(void);
};

int CDispatcher_AddCtrlMsgListener(void *owner, void *dispatcher, int msg, void (*cb)(void), void *ctx) __asm__("FUN_0804808c");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx) __asm__("FUN_08048e54");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_080473a4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

void sDmlMgr_Ctrl_ResetCB(void) __asm__("FUN_0804c4fc");
void sDmlMgr_Common_RespCB(void) __asm__("FUN_0804c4b4");
void sDmlMgr_Common_EvntCB(void) __asm__("FUN_0804c3e4");

extern const struct DmlMgr_abrtCb DmlMgr_cbTable[] __asm__("d_082421a0");

extern const char msg_ctrlFailed[] __asm__("s_08240b6c");
extern const char msg_callFailed[] __asm__("s_08240bb4");
extern const char msg_respFailed[] __asm__("s_08240bfc");
extern const char msg_abrtFailed[] __asm__("s_08240c44");
extern const char msg_evntFailed[] __asm__("s_08240c8c");

int DmlMgr_RegisterCallbacks(struct DmlMgr *m) __asm__("FUN_0804b9cc");

int DmlMgr_RegisterCallbacks(struct DmlMgr *m)
{
    int fail = 0;
    const struct DmlMgr_callCb *c;
    const struct DmlMgr_abrtCb *a;

    if (m == 0)
        fail = 1;
    else {
        if (CDispatcher_AddCtrlMsgListener(m->owner, m->disp->dispatcher, 12, sDmlMgr_Ctrl_ResetCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
        }
        c = (const struct DmlMgr_callCb *)(DmlMgr_cbTable + 2);
        if (c->msg != 0 && !fail)
            do {
                if (CDispatcher_AddCallMsgListener(m->owner, m->disp->dispatcher, c->msg, c->a, c->b, c->call, m) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                } else
                    c++;
            } while (c->msg != 0 && !fail);
        if (CDispatcher_AddRespMsgListenerSrc(m->owner, m->disp->dispatcher, m->disp->name, sDmlMgr_Common_RespCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_respFailed);
        }
        a = DmlMgr_cbTable;
        if (a->msg != 0 && !fail)
            do {
                if (CDispatcher_AddAbrtMsgListener(m->owner, m->disp->dispatcher, a->msg, a->abrt, m) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_abrtFailed);
                } else
                    a++;
            } while (a->msg != 0 && !fail);
        if (CDispatcher_AddEvntMsgListener(m->owner, m->disp->dispatcher, m->disp->name, sDmlMgr_Common_EvntCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_evntFailed);
        }
    }
    return fail;
}
