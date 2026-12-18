/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
int FUN_0804948c();
int FUN_080cd5e4();

int TtsUtil_1807(int a0, int a1, int a2) __asm__("FUN_080cd678");

int TtsUtil_1807(int a0, int a1, int a2)
{
    int t1, t3;
    t1 = (a1 * a2);
    t3 = FUN_0804948c((a1 * a2));
    if ((t3 == 0))
        goto L2;
    FUN_080cd5e4(t3, 0, t1);
L2:
    return t3;
}

void TtsUtil_1808(int a0, int a1) __asm__("FUN_080cd6b4");

void TtsUtil_1808(int a0, int a1)
{
    FUN_08049454(a1);
}
