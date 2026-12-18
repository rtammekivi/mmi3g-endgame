/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
int FUN_08111db4();

int TtsUtil_1870(int a0) __asm__("FUN_080dacb4");

int TtsUtil_1870(int a0)
{
    int t1, t4;
    if ((a0 == 0)) {
        t4 = -2;
        goto L3;
    }
    t1 = F(a0, 8, int);
    if ((F(a0, 8, int) == 0)) {
        t4 = -2;
        goto L3;
    }
    FUN_08049454(t1);
    FUN_08049454(a0);
    t4 = 0;
L3:
    return t4;
}

int TtsUtil_1871(int a0) __asm__("FUN_080dace8");

int TtsUtil_1871(int a0)
{
    if ((a0 == 0))
        goto L2;
    return FUN_08111db4(F(a0, 8, int));
L2:
    return -2;
}
