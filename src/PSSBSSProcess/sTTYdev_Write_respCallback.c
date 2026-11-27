/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev_WriteCtx {
    void (*cb)(int ok, void *arg);
    void *arg;
};

int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int TTYdev_WriteErrorToValue(const char *s) __asm__("FUN_0815fecc");
void sTTYdev_Write_respCallback(void *gcf, struct TTYdev_WriteCtx *ctx) __asm__("FUN_0815fb64");

extern const char str_error[] __asm__("s_0835154c");

void sTTYdev_Write_respCallback(void *gcf, struct TTYdev_WriteCtx *ctx)
{
    const char *error = 0;
    int err = 3;

    if (GCFStruct_GetIdentifier(gcf, str_error, &error) == 0)
        err = TTYdev_WriteErrorToValue(error);
    ctx->cb(err == 0, ctx->arg);
    internStarRec_PAL_free(ctx);
}
