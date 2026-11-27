/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RemoteCtrl_ctx {
    void *owner;
};

struct RemoteCtrl;

struct RcssSwDl {
    struct RemoteCtrl *rc;
    int mode;
    unsigned int state;
    void *mutex;
    void *shutdownSema;
    void *processSema;
    char queue[0xc4 - 0x18];
    void *thread;
    char timer[0xd4 - 0xc8];
    int timeoutPending;
    char padd8[0x1b0 - 0xd8];
};

struct RemoteCtrl {
    struct RemoteCtrl_ctx *ctx;
    char pad4[0x92f0 - 4];
    struct RcssSwDl swdl;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int RcssSwDl_TimerRunning(void *timer) __asm__("FUN_08104e80");
int RcssSwDl_CheckTimeout(struct RemoteCtrl *rc) __asm__("FUN_08100480");

extern const char msg_ctoMutexWait[] __asm__("s_082ef284");
extern const char msg_ctoMutexSignal[] __asm__("s_082ef2c4");
extern const char msg_ctoSemaSignal[] __asm__("s_082ef304");

int RcssSwDl_CheckTimeout(struct RemoteCtrl *rc)
{
    if (rc == 0 || rc->swdl.timeoutPending == 0 || RcssSwDl_TimerRunning(rc->swdl.timer) != 0)
        return;
    if (StarRec_PAL_MutexWait(rc->swdl.mutex) != 0) {
        CDispatcher_SendError2Router(rc->ctx->owner, msg_ctoMutexWait);
    } else {
        rc->swdl.timeoutPending = 0;
        if (StarRec_PAL_MutexSignal(rc->swdl.mutex) != 0)
            CDispatcher_SendError2Router(rc->ctx->owner, msg_ctoMutexSignal);
    }
    if (StarRec_PAL_SemaSignal(rc->swdl.processSema) != 0) {
        if (rc != 0)
            CDispatcher_SendError2Router(rc->ctx->owner, msg_ctoSemaSignal);
    }
}
