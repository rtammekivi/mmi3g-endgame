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

const char *DialUp_ResultToString(int value) __asm__("FUN_08160c58");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void sDialUp_SysCallRespCallback(int status, int result, struct DialUpCallCtx *ctx) __asm__("FUN_08160d20");

extern const char str_result[] __asm__("s_08351afc");

void sDialUp_SysCallRespCallback(int status, int result, struct DialUpCallCtx *ctx)
{
    if (status == 1) {
        GCFStruct_AppendIdentFV(ctx->resp, str_result, DialUp_ResultToString(result));
        if (CDispatcher_SendGCFStruct2Router(ctx->d->owner, ctx->resp) == 0)
            ctx->resp = 0;
    }
    if (ctx->resp != 0)
        GCFStruct_FreeGCFStruct(ctx->resp);
    internStarRec_PAL_free(ctx->args);
    internStarRec_PAL_free(ctx);
}
