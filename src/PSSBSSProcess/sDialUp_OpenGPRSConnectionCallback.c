/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUp {
    void *owner;
    void *msgMgr;
    void *procList;
};

struct DialUpCallCtx {
    struct DialUp *d;
    void *resp;
    void *args;
};

int DialUp_OpenGPRS(void *args, void **procList) __asm__("FUN_08161df4");
void sDialUp_SysCallRespCallback(int status, int result, struct DialUpCallCtx *ctx) __asm__("FUN_08160d20");
void sDialUp_OpenGPRSConnectionCallback(struct DialUpCallCtx *ctx, int status) __asm__("FUN_08160f4c");

void sDialUp_OpenGPRSConnectionCallback(struct DialUpCallCtx *ctx, int status)
{
    int result = 5;

    if (status == 1)
        result = DialUp_OpenGPRS(ctx->args, &ctx->d->procList);
    sDialUp_SysCallRespCallback(status, result, ctx);
}
