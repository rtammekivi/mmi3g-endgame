/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void TtsTab_1598(int a0) __asm__("FUN_080b272a");

void TtsTab_1598(int a0)
{
    F(a0, 112, int) = 1;
    F(a0, 116, int) = 2;
}
