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
    unsigned int len;
    unsigned int remaining;
    void *buf;
    char padf0[0x1b0 - 0xf0];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int RemoteCtrl_SendMsg(struct RemoteCtrl *rc, int id, void *data, int len) __asm__("FUN_08107198");
int RcssSwDl_ReqFileData(struct RcssSwDl *s, unsigned int size) __asm__("FUN_08100720");
int RcssSwDl_CbReadFile(struct RcssSwDl *s, void *dst, unsigned int size) __asm__("FUN_08100cd8");

extern const char fmt_crfSizeMismatch[] __asm__("s_082efa4c");
extern const char msg_crfReqFileData[] __asm__("s_082efaa4");
extern const char msg_crfReadFile[] __asm__("s_082efad8");

int RcssSwDl_CbReadFile(struct RcssSwDl *s, void *dst, unsigned int size)
{
    char msg[300];
    unsigned int req;
    int ret = 1;
    struct RemoteCtrl *rc;

    if (s == 0)
        return 0;
    rc = s->rc;
    if (rc == 0)
        return -1;
    if (s->buf != 0 && s->len != 0) {
        if (s->len != size) {
            StarRec_PAL_sprintf(msg, fmt_crfSizeMismatch, s->len, size);
            CDispatcher_SendError2Router(rc->ctx->owner, msg);
            ret = 0;
        } else {
            StarRec_PAL_memcpy(dst, s->buf, size);
        }
    } else if (RcssSwDl_ReqFileData(s, size) == 0) {
        if (rc != 0)
            CDispatcher_SendError2Router(rc->ctx->owner, msg_crfReqFileData);
        ret = 0;
    } else {
        StarRec_PAL_memcpy(dst, s->buf, s->len);
    }
    if (s->buf != 0) {
        internStarRec_PAL_free(s->buf);
        s->buf = 0;
        s->len = 0;
    }
    if (s->remaining != 0) {
        req = 0x400;
        if (s->remaining < 0x400)
            req = s->remaining;
        s->noRequest = 1;
        if (RemoteCtrl_SendMsg(rc, 87, &req, 0) == 0) {
            s->noRequest = 0;
            if (rc != 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_crfReadFile);
            ret = 0;
        }
    }
    return ret - 1;
}
