/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
int DD_IsCallState(int state) __asm__("FUN_0807c3c0");

int DD_IsCallState(int state)
{
    int ret = 0;

    if (state >= 5 && state <= 8)
        ret = 1;
    return ret;}
