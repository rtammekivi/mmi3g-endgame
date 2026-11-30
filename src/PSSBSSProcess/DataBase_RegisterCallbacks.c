/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataBase {
    int f00;
    int f04;
    void *owner;
    void **dispatcher;
};

struct DataBase_cb {
    const char *msg;
    const char *a;
    const char *b;
    void (*call)(void);
    void (*abrt)(void);
};

int CDispatcher_AddCtrlMsgListener(void *owner, void *dispatcher, int msg, void (*cb)(void), void *ctx) __asm__("FUN_0804808c");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx) __asm__("FUN_08048e54");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

void sDataBase_Ctrl_ResetCB(void) __asm__("FUN_080a5aa0");

extern const char d_082c5b83[] __asm__("d_082c5b83");

extern const char msg_ctrlFailed[] __asm__("s_082c4a30");
extern const char msg_callFailed[] __asm__("s_082c4a78");
extern const char msg_abrtFailed[] __asm__("s_082c4ac0");

int DataBase_RegisterCallbacks(struct DataBase *m) __asm__("FUN_080a58f0");

int DataBase_RegisterCallbacks(struct DataBase *m)
{
    int ret = 0;
    const struct DataBase_cb *cb;

    if (m == 0)
        ret = 1;
    else {
        if (CDispatcher_AddCtrlMsgListener(m->owner, *m->dispatcher, 12, sDataBase_Ctrl_ResetCB, m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
        }
        cb = (const struct DataBase_cb *)(d_082c5b83 + 1);
        while (cb->msg != 0) {
            if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, cb->msg, cb->a, cb->b, cb->call, m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_callFailed);
            } else if (CDispatcher_AddAbrtMsgListener(m->owner, *m->dispatcher, cb->msg, cb->abrt, m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_abrtFailed);
            } else
                cb++;
        }
    }
    return ret;
}
