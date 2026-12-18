/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804948c();
int FUN_080cd5e4();

int TtsUtil_1827(int a0, int a1) __asm__("FUN_080d2e18");

int TtsUtil_1827(int a0, int a1)
{
    int t5, t9;
    if ((a1 == F(a0, 776, int)))
        goto L5;
    if (!(F(a0, 108, int) == 0)) {
        t9 = 2;
        goto L6;
    }
    F(a0, 776, int) = a1;
    if ((F(a0, 744, int) == 2)) {
        t9 = 0;
        goto L6;
    }
    t5 = FUN_0804948c(((F(a0, 748, int) * a1) + 1));
    F(a0, 780, int) = t5;
    if ((t5 == 0)) {
        t9 = 4;
        goto L6;
    }
    FUN_080cd5e4(t5, 0, ((F(a0, 748, int) * a1) + 1));
L5:
    t9 = 0;
L6:
    return t9;
}
