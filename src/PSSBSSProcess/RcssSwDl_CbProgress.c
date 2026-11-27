/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RemoteCtrl_ctx {
    void *owner;
};

struct RemoteCtrl {
    struct RemoteCtrl_ctx *ctx;
    char pad4[0x92f8 - 4];
    unsigned int swdlState;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int RemoteCtrl_SendMsg(struct RemoteCtrl *rc, int id, void *data, int len) __asm__("FUN_08107198");
int RcssSwDl_CbProgress(struct RemoteCtrl *rc, int progress) __asm__("FUN_08100640");

extern const char msg_cbProgress[] __asm__("s_082ef3b8");

int RcssSwDl_CbProgress(struct RemoteCtrl *rc, int progress)
{
    if (rc != 0 && RemoteCtrl_SendMsg(rc, 88, &rc->swdlState, progress) == 0)
        CDispatcher_SendError2Router(rc->ctx->owner, msg_cbProgress);
}
