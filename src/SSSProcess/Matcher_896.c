/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080495a4();

int Matcher_896(int a0) __asm__("FUN_0807d1dc");

int Matcher_896(int a0)
{
    int t1, t2, t3, t4;
    if ((a0 == 0)) {
        t4 = 0;
        goto L3;
    }
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0)) {
        t4 = 1;
        goto L3;
    }
    t2 = FUN_080495a4(t1);
    t3 = (t2 == 0);
    t4 = t3;
L3:
    return t4;
}
