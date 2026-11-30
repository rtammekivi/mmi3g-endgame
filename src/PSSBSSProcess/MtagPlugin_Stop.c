/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int MtagPlugin_state __asm__("d_0839eecc");

int MtagPlugin_Stop(void) __asm__("FUN_080a6aa0");

int MtagPlugin_Stop(void)
{
    int ret = 0;

    if (MtagPlugin_state == 1)
        MtagPlugin_state = 0;
    else
        ret = 4;
    return ret;
}
