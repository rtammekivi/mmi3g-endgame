/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RemoteCtrl_ctx {
    void *owner;
};

struct RemoteCtrl {
    struct RemoteCtrl_ctx *ctx;
    unsigned int flags;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int RcssSwDl_Init(struct RemoteCtrl *rc, int mode) __asm__("FUN_08100178");
int RemoteCtrl_SetState(struct RemoteCtrl *rc, int a, int b, int c) __asm__("FUN_08107198");
int RcssSwDl_IsActive(void *p) __asm__("FUN_081003dc");
int RcssSwDl_CheckActivate(struct RemoteCtrl *rc, const char *line) __asm__("FUN_081003f0");

extern const char str_error103[] __asm__("s_082ef240");
extern const char str_bthsPrompt[] __asm__("s_082ef24c");
extern const char msg_checkActivateInitFailed[] __asm__("s_082ef254");

int RcssSwDl_IsActive(void *p)
{
    if (p == 0)
        return 0;
    return 1;
}

int RcssSwDl_CheckActivate(struct RemoteCtrl *rc, const char *line)
{
    int ret = 0;

    if (rc == 0)
        return 0;
    if (StarRec_PAL_strcmp(str_error103, line) == 0 || StarRec_PAL_strcmp(str_bthsPrompt, line) == 0) {
        if (RcssSwDl_Init(rc, 1) == 0) {
            CDispatcher_SendError2Router(rc->ctx->owner, msg_checkActivateInitFailed);
        } else {
            rc->flags |= 4;
            RemoteCtrl_SetState(rc, 5, 0, 2);
        }
        ret = 1;
    }
    return ret;
}
