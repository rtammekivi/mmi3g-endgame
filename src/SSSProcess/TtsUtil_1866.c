/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int TtsUtil_1866(int a0, int a1) __asm__("FUN_080d9d3c");

int TtsUtil_1866(int a0, int a1)
{
    int t3;
    if ((a0 == 0)) {
        t3 = 1;
        goto L4;
    }
    if ((a1 == 0)) {
        t3 = 1;
        goto L4;
    }
    if (!(F(a0, 108, int) == 0)) {
        t3 = 2;
        goto L4;
    }
    F(a0, 876, int) = F(a1, 20, int);
    F(a0, 880, int) = F(a1, 12, int);
    t3 = 0;
L4:
    return t3;
}
