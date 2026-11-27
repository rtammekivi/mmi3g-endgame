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
    char queue[0x2c];
    char queueBuf[0xc4 - 0x44];
    void *thread;
    char padc8[0x1b0 - 0xc8];
};

struct RemoteCtrl {
    struct RemoteCtrl_ctx *ctx;
    char pad4[0x92f0 - 4];
    struct RcssSwDl swdl;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int StarRec_PAL_SemaInit(void **sema, int count) __asm__("FUN_08047120");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, void (*func)(void *), void *arg) __asm__("FUN_08048984");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MsgQ_Init(void *q, int size, int count, void *buf) __asm__("FUN_08159474");
int bths_dld_init(struct RcssSwDl *s, struct RemoteCtrl *rc, void (*cb)(void)) __asm__("FUN_08101050");
void RcssSwDl_DldCallback(void) __asm__("FUN_0810713c");
void RcssSwDlThread(void *arg) __asm__("FUN_0810084c");
int RemoteCtrl_SendMsg(struct RemoteCtrl *rc, int id, void *data, int len) __asm__("FUN_08107198");
int RcssSwDl_Done(struct RemoteCtrl *rc) __asm__("FUN_0810006c");
int RcssSwDl_Init(struct RemoteCtrl *rc, int mode) __asm__("FUN_08100178");

extern const char msg_initAlreadyWorking[] __asm__("s_082eef7c");
extern const char msg_initMutexWait[] __asm__("s_082eefa8");
extern const char msg_initMutexSignal[] __asm__("s_082eefe0");
extern const char msg_initSemaSignal[] __asm__("s_082ef018");
extern const char msg_initNextCommand[] __asm__("s_082ef054");
extern const char msg_initMutexInit[] __asm__("s_082ef07c");
extern const char msg_initShutdownSema[] __asm__("s_082ef0a4");
extern const char msg_initProcessSema[] __asm__("s_082ef0e0");
extern const char msg_initMsgQ[] __asm__("s_082ef11c");
extern const char msg_initBthsDld[] __asm__("s_082ef158");
extern const char name_rcssSwDlThread[] __asm__("s_082ef180");
extern const char msg_initThreadInit[] __asm__("s_082ef190");
extern const char msg_initThreadCreate[] __asm__("s_082ef1d0");
extern const char msg_initProgress[] __asm__("s_082ef210");

int RcssSwDl_Init(struct RemoteCtrl *rc, int mode)
{
    int ret = 1;

    if (rc == 0) {
        ret = 0;
        return 0;
    }
    if (rc->swdl.state != 0) {
        if (mode == 0) {
            CDispatcher_SendInfo2Router(rc->ctx->owner, msg_initAlreadyWorking);
            return 1;
        }
        if (StarRec_PAL_MutexWait(rc->swdl.mutex) != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_initMutexWait);
            ret = 0;
        } else {
            rc->swdl.mode = mode;
            if (StarRec_PAL_MutexSignal(rc->swdl.mutex) != 0) {
                CDispatcher_SendError2Router(rc->ctx->owner, msg_initMutexSignal);
                ret = 0;
            }
            if (StarRec_PAL_SemaSignal(rc->swdl.processSema) != 0) {
                CDispatcher_SendError2Router(rc->ctx->owner, msg_initSemaSignal);
                ret = 0;
            } else {
                CDispatcher_SendInfo2Router(rc->ctx->owner, msg_initNextCommand);
            }
        }
    } else {
        rc->swdl.state = 1;
        StarRec_PAL_memset(&rc->swdl, 0, sizeof(rc->swdl));
        rc->swdl.rc = rc;
        rc->swdl.mode = mode;
        if (StarRec_PAL_MutexInit(&rc->swdl.mutex) != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_initMutexInit);
            ret = 0;
        }
        if (StarRec_PAL_SemaInit(&rc->swdl.shutdownSema, 0) != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_initShutdownSema);
            ret = 0;
        } else if (StarRec_PAL_SemaInit(&rc->swdl.processSema, 0) != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_initProcessSema);
            ret = 0;
        } else if (MsgQ_Init(rc->swdl.queue, 0x80, 1, rc->swdl.queueBuf) != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_initMsgQ);
            ret = 0;
        } else if (bths_dld_init(&rc->swdl, rc, RcssSwDl_DldCallback) != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_initBthsDld);
            ret = 0;
        } else if (StarRec_PAL_ThreadInit(&rc->swdl.thread, name_rcssSwDlThread, 3) != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_initThreadInit);
            ret = 0;
        } else if (StarRec_PAL_ThreadCreate(rc->swdl.thread, RcssSwDlThread, rc) != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_initThreadCreate);
            ret = 0;
        } else {
            rc->swdl.state = 2;
        }
        if (RemoteCtrl_SendMsg(rc, 90, &ret, ret) == 0) {
            if (rc != 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_initProgress);
            ret = 0;
        }
        if (ret == 0)
            RcssSwDl_Done(rc);
    }
    return ret;
}
