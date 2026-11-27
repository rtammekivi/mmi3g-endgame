/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATCtx {
    void *cmds;
};

int AT_DeInit(struct ATCtx *at) __asm__("FUN_08157852");

int AT_DeInit(struct ATCtx *at)
{
    int ret = 0;

    if (at == 0)
        ret = 2;
    else if (at->cmds == 0)
        ret = 2;
    else
        at->cmds = 0;
    return ret;
}
