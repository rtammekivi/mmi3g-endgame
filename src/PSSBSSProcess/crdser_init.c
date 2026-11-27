/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

int crdser_init(void *ctx) __asm__("FUN_08211d80");
int crdser_nop(void) __asm__("FUN_08211df0");

int crdser_init(void *ctx)
{
    struct crdser_info *info = (struct crdser_info *)btmgr_getLocalInfo();
    int ret = 3;

    if (ctx != 0) {
        crdser_flag = 0;
        crdser_ctx = ctx;
        crdser_cfg.sniff.attempt = info->attempt;
        crdser_cfg.sniff.intv.max = info->intv.max;
        crdser_cfg.sniff.intv.min = info->intv.min;
        crdser_cfg.sniff.timeout = info->timeout;
        crdser_cfg.sniff.mode = info->mode;
        crdser_cfg.f0c = info->f8;
        ret = 0;
    }
    return ret;
}

int crdser_nop(void)
{
    return 0;
}
