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
    char pad18[0xdc - 0x18];
    int noRequest;
    int file;
    unsigned int len;
    unsigned int remaining;
    void *buf;
    char padf0[0x1b0 - 0xf0];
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
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int RcssSwdl_ReadFile(struct RemoteCtrl *rc, const void *data, unsigned int len) __asm__("FUN_08100df0");

extern const char msg_rfMutexWait[] __asm__("s_082efb10");
extern const char msg_rfStillAllocated[] __asm__("s_082efb4c");
extern const char msg_rfNoData[] __asm__("s_082efb88");
extern const char msg_rfCalloc[] __asm__("s_082efbb8");
extern const char msg_rfMutexSignal[] __asm__("s_082efbe8");
extern const char msg_rfSemaSignal[] __asm__("s_082efc24");

int RcssSwdl_ReadFile(struct RemoteCtrl *rc, const void *data, unsigned int len)
{
    if (rc == 0)
        return;
    if (StarRec_PAL_MutexWait(rc->swdl.mutex) != 0) {
        CDispatcher_SendError2Router(rc->ctx->owner, msg_rfMutexWait);
    } else {
        rc->swdl.noRequest = 0;
        if (rc->swdl.buf != 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_rfStillAllocated);
            internStarRec_PAL_free(rc->swdl.buf);
            rc->swdl.buf = 0;
        }
        rc->swdl.len = 0;
        if (len == 0 || data == 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_rfNoData);
        } else {
            rc->swdl.remaining -= len;
            rc->swdl.len = len;
            rc->swdl.buf = internStarRec_PAL_calloc(len, 1);
            if (rc->swdl.buf == 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_rfCalloc);
            else
                StarRec_PAL_memcpy(rc->swdl.buf, data, len);
        }
        if (StarRec_PAL_MutexSignal(rc->swdl.mutex) != 0) {
            if (rc != 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_rfMutexSignal);
        }
    }
    if (StarRec_PAL_SemaSignal(rc->swdl.processSema) != 0) {
        if (rc != 0)
            CDispatcher_SendError2Router(rc->ctx->owner, msg_rfSemaSignal);
    }
}
