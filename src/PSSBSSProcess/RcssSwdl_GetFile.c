/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RemoteCtrl_ctx {
    void *owner;
};

struct RcssSwDl {
    void *rc;
    int mode;
    unsigned int state;
    void *mutex;
    void *shutdownSema;
    void *processSema;
    char pad18[0xe0 - 0x18];
    int file;
    char pade4[0x1b0 - 0xe4];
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
int RcssSwdl_GetFile(struct RemoteCtrl *rc, int *file) __asm__("FUN_08100684");

extern const char msg_gfMutexWait[] __asm__("s_082ef3f0");
extern const char msg_gfMutexSignal[] __asm__("s_082ef428");
extern const char msg_gfSemaSignal[] __asm__("s_082ef464");

int RcssSwdl_GetFile(struct RemoteCtrl *rc, int *file)
{
    if (rc == 0)
        return;
    if (StarRec_PAL_MutexWait(rc->swdl.mutex) != 0) {
        CDispatcher_SendError2Router(rc->ctx->owner, msg_gfMutexWait);
    } else {
        rc->swdl.file = *file;
        if (StarRec_PAL_MutexSignal(rc->swdl.mutex) != 0)
            CDispatcher_SendError2Router(rc->ctx->owner, msg_gfMutexSignal);
    }
    if (StarRec_PAL_SemaSignal(rc->swdl.processSema) != 0) {
        if (rc != 0)
            CDispatcher_SendError2Router(rc->ctx->owner, msg_gfSemaSignal);
    }
}
