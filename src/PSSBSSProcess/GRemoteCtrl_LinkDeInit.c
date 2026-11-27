/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct ATCtx;

int AT_DeInit(struct ATCtx *at) __asm__("FUN_08157852");
int GRemoteCtrl_LinkDeInit(struct ATCtx *at) __asm__("FUN_08114bdc");

int GRemoteCtrl_LinkDeInit(struct ATCtx *at)
{
    if (AT_DeInit(at) != 0)
        return 1;
    return 0;
}
