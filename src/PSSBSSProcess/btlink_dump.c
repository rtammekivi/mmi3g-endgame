/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

extern const char fmt_dangling[] __asm__("s_08385a00");
extern const char str_none[] __asm__("s_08385a14");
extern const char fmt_drv[] __asm__("s_08385a18");
extern const char *btlink_stateNames[] __asm__("d_083b6680");

int btlink_dump(struct btlink_dumpctx **pctx, char *buf)
{
    struct btlink_dumpctx *ctx = *pctx;
    char tmp[28];
    int len;

    if (ctx == 0) {
        ctx = bt_alloc(sizeof *ctx);
        *pctx = ctx;
        ctx->line = 0;
    }
    switch (ctx->line) {
    case 0:
        (*pctx)->line = 1660;
        return 0;
    case 1660:
        for (ctx->i = 0; ctx->i < 2; ctx->i++) {
            if (btlink_chans[ctx->i].state) {
                StarRec_PAL_sprintf(buf, fmt_drv, ctx->i, btlink_stateNames[btlink_chans[ctx->i].f4],
                                    btlink_chans[ctx->i].f4 ? bt_addr2str(btlink_chans[ctx->i].addr, tmp) : str_none);
                len = StarRec_PAL_strlen(buf);
                (*pctx)->line = 1669;
                return len;
    case 1669:
                ;
            }
        }
        for (ctx->i = 0; ctx->i < 2; ctx->i++) {
            if (btlink_entries[ctx->i].used) {
                StarRec_PAL_sprintf(buf, fmt_dangling, bt_addr2str(btlink_entries[ctx->i].addr, tmp));
                len = StarRec_PAL_strlen(buf);
                (*pctx)->line = 1677;
                return len;
    case 1677:
                ;
            }
        }
    }
    bt_free(*pctx);
    *pctx = 0;
    return 0;
}
