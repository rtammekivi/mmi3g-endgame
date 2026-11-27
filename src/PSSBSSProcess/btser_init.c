/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

int btser_init(void *ctx) __asm__("FUN_0820bdac");
int btser_nop(void) __asm__("FUN_0820be1c");

int btser_init(void *ctx)
{
    struct btser_info *info = (struct btser_info *)btmgr_getLocalInfo();
    int ret = 3;

    if (ctx != 0) {
        btser_flag = 0;
        btser_ctx = ctx;
        btser_cfg.sniff.attempt = info->attempt;
        btser_cfg.sniff.intv.max = info->intv.max;
        btser_cfg.sniff.intv.min = info->intv.min;
        btser_cfg.sniff.timeout = info->timeout;
        btser_cfg.sniff.mode = info->mode;
        btser_cfg.f0c = info->f8;
        ret = 0;
    }
    return ret;
}

int btser_nop(void)
{
    return 0;
}
