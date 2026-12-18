/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080cd5e4();

void TtsUtil_1812(int a0) __asm__("FUN_080d19f8");

void TtsUtil_1812(int a0)
{
    int t1;
    t1 = F(a0, 160, int);
    F(a0, 68, int) = (F(a0, 160, int) + 1);
    F(a0, 104, int) = -1;
    if ((F(a0, 136, int) == 0))
        goto L2;
    FUN_080cd5e4(F(a0, 132, int), 0, (t1 + t1));
    FUN_080cd5e4(F(a0, 136, int), 0, (F(a0, 160, int) << 2));
    FUN_080cd5e4(F(a0, 140, int), 0, (F(a0, 160, int) + F(a0, 160, int)));
    F(F(a0, 116, int), 0, int) = 0;
L2:
    ;
}
