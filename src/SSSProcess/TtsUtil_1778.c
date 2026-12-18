/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int TtsUtil_1778(int a0) __asm__("FUN_080cc178");

int TtsUtil_1778(int a0)
{
    F(a0, 172, int) = 0;
    F(a0, 156, int) = 0;
    return 0;
}

int TtsUtil_1779(int a0) __asm__("FUN_080cc190");

int TtsUtil_1779(int a0)
{
    return (a0 + 156);
}
