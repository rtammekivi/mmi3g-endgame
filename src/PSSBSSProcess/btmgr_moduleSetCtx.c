/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int btmgr_moduleSetCtx(int ctx, const char *name) __asm__("FUN_08202a24");

int btmgr_moduleSetCtx(int ctx, const char *name)
{
    int ret = 5;
    int i;

    if (btmgr.busy != 0)
        return 2;
    if (ctx == 0)
        return 3;
    if (name == 0)
        return 3;
    for (i = 0; (btmgr.modules[i].start != 0) & (ret == 5); i++) {
        if (StarRec_PAL_strcmp(name, btmgr.modules[i].name) == 0) {
            btmgr.modules[i].f18 = ctx;
            ret = 0;
        }
    }
    return ret;
}
