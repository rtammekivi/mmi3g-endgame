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
    char pad18[0xdc - 0x18];
    int noRequest;
    int file;
    int len;
    char pade8[0xec - 0xe8];
    void *buf;
    char padf0[0x1b0 - 0xf0];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int RemoteCtrl_SendMsg(struct RemoteCtrl *rc, int id, void *data, int len) __asm__("FUN_08107198");
int RcssSwDl_ReqFileData(struct RcssSwDl *s, int size) __asm__("FUN_08100720");

extern const char msg_rfdStillAllocated[] __asm__("s_082ef4a4");
extern const char msg_rfdReadFile[] __asm__("s_082ef4e4");
extern const char msg_rfdMutexSignal[] __asm__("s_082ef51c");
extern const char msg_rfdSemaWait[] __asm__("s_082ef55c");
extern const char msg_rfdMutexWait[] __asm__("s_082ef5a0");
extern const char msg_rfdReadData[] __asm__("s_082ef5dc");

int RcssSwDl_ReqFileData(struct RcssSwDl *s, int size)
{
    int ret = 1;
    struct RemoteCtrl *rc;

    if (s == 0)
        return 0;
    rc = s->rc;
    if (rc == 0)
        return -1;
    if (s->buf != 0) {
        ret = 0;
        CDispatcher_SendError2Router(rc->ctx->owner, msg_rfdStillAllocated);
        internStarRec_PAL_free(s->buf);
        s->buf = 0;
    } else {
        s->len = 0;
        if (s->noRequest == 0 && RemoteCtrl_SendMsg(rc, 87, &size, 0) == 0) {
            ret = 0;
            CDispatcher_SendError2Router(rc->ctx->owner, msg_rfdReadFile);
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            if (rc != 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_rfdMutexSignal);
            ret = 0;
        } else if (StarRec_PAL_SemaWait(s->processSema) != 0) {
            if (rc != 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_rfdSemaWait);
            ret = 0;
        } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
            if (rc != 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_rfdMutexWait);
            ret = 0;
        } else if (s->buf == 0 || s->len != size) {
            if (rc != 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_rfdReadData);
            ret = 0;
            if (s->buf != 0)
                internStarRec_PAL_free(s->buf);
            s->buf = 0;
            s->len = 0;
        }
    }
    return ret;
}
