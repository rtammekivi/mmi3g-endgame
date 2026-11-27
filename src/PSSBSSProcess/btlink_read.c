/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");

int btlink_read(struct btlink_readctx **pctx, char *out, int n)
{
    int k = 0;
    struct btlink_readctx *ctx = *pctx;
    int remaining;

    if (out == 0) {
        if (ctx->dump != 0) {
            bt_free(ctx->dump);
            ctx->dump = 0;
        }
        bt_free(*pctx);
        *pctx = 0;
        return 0;
    }
    remaining = n;
    if (ctx == 0) {
        ctx = bt_alloc(sizeof *ctx);
        ctx->line = 0;
        *pctx = ctx;
    }
    switch (ctx->line) {
    case 0:
        ctx->left = 0;
        ctx->dump = 0;
        btlink_dump(&ctx->dump, ctx->p);
        (*pctx)->line = 1710;
        return 0;
    case 1710:
        while (remaining) {
            if (ctx->left == 0) {
                ctx->p = ctx->buf;
                ctx->left = btlink_dump(&ctx->dump, ctx->p);
                if (ctx->left == 0)
                    break;
            }
            k = remaining <= ctx->left ? remaining : ctx->left;
            StarRec_PAL_memcpy(out, ctx->p, k);
            out += k;
            remaining -= k;
            ctx->p += k;
            ctx->left -= k;
        }
        k = n - remaining;
        if (remaining == 0)
            return k;
    }
    bt_free(*pctx);
    *pctx = 0;
    return k;
}
