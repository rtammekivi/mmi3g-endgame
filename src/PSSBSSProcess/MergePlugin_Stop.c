/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int MergePlugin_state __asm__("d_0839eed4");

int MergePlugin_Stop(void) __asm__("FUN_080a7c94");

int MergePlugin_Stop(void)
{
    int ret = 0;

    if (MergePlugin_state == 1)
        MergePlugin_state = 0;
    else
        ret = 4;
    return ret;
}
