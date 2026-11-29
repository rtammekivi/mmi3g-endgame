/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int BssHspgw_CheckParams(void *self, void *msg) __asm__("FUN_081b7a10");

int BssHspgw_CheckParams(void *self, void *msg)
{
    int ret = 1;

    if (self != 0)
        ret = msg == 0;
    return ret;
}
