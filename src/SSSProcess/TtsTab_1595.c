/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void TtsTab_1595(int a0, int a1) __asm__("FUN_080b26e8");

void TtsTab_1595(int a0, int a1)
{
    if ((a0 == 0))
        goto L2;
    F(a0, 56, int) = a1;
L2:
    ;
}

void TtsTab_1596(int a0, int a1) __asm__("FUN_080b26fc");

void TtsTab_1596(int a0, int a1)
{
    if ((a0 == 0))
        goto L2;
    F(a0, 160, int) = a1;
L2:
    ;
}
