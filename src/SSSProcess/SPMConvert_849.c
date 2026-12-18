/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080495a4();

int SPMConvert_849(int a0) __asm__("FUN_08077f7c");

int SPMConvert_849(int a0)
{
    int t2, t3, t4;
    if ((a0 == 0)) {
        t4 = 0;
        goto L2;
    }
    t2 = FUN_080495a4(F(a0, 0, int));
    F(a0, 0, int) = 0;
    t3 = (t2 == 0);
    t4 = t3;
L2:
    return t4;
}
