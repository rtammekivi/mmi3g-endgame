/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RemoteCtrl_ctx {
    void *owner;
};

struct RemoteCtrl {
    struct RemoteCtrl_ctx *ctx;
};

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

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int MsgQ_Get(void *q, void *msg) __asm__("FUN_081595b4");
int RcssSwDl_TimerStart(void *timer, unsigned short ms) __asm__("FUN_08104e08");
int RcssSwDl_QueueRead(struct RcssSwDl *s, void *msg, unsigned short timeout) __asm__("FUN_08100f14");

extern const char msg_qrMutexSignal[] __asm__("s_082efc68");
extern const char msg_qrSemaWait[] __asm__("s_082efca4");
extern const char msg_qrMutexWait[] __asm__("s_082efce4");
extern const char msg_qrTimeout[] __asm__("s_082efd20");

int RcssSwDl_QueueRead(struct RcssSwDl *s, void *msg, unsigned short timeout)
{
    int ret = 1;
    struct RemoteCtrl *rc;

    if (s == 0)
        return 0;
    rc = s->rc;
    if (rc == 0)
        return 0;
    if (MsgQ_Get(s->queue, msg) == 0) {
        if (timeout == 0)
            return 0;
        RcssSwDl_TimerStart(s->timer, timeout);
        s->timeoutPending = 1;
        do {
            if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                if (rc != 0)
                    CDispatcher_SendError2Router(rc->ctx->owner, msg_qrMutexSignal);
                ret = 0;
            } else if (StarRec_PAL_SemaWait(s->processSema) != 0) {
                if (rc != 0)
                    CDispatcher_SendError2Router(rc->ctx->owner, msg_qrSemaWait);
                ret = 0;
            } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
                if (rc != 0)
                    CDispatcher_SendError2Router(rc->ctx->owner, msg_qrMutexWait);
                ret = 0;
            } else if (MsgQ_Get(s->queue, msg) != 0) {
                s->timeoutPending = 0;
            } else if (s->timeoutPending == 0) {
                if (rc != 0)
                    CDispatcher_SendInfo2Router(rc->ctx->owner, msg_qrTimeout);
                ret = 0;
            }
        } while (s->timeoutPending != 0);
    }
    return ret;
}
