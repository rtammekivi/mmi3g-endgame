/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804948c();

int SSDsr_2142(int a0) __asm__("FUN_080f2370");

int SSDsr_2142(int a0)
{
    int t1, t2;
    t2 = 1;
    if ((a0 == 0))
        goto L2;
    t1 = FUN_0804948c(32);
    F(a0, 0, int) = t1;
    if (!(t1 == 0))
        goto L3;
L2:
    t2 = 0;
    goto L4;
L3:
    F(t1, 4, int) = 0;
    F(t1, 8, int) = 0;
    F(t1, 16, int) = 0;
    F(t1, 20, int) = 0;
    F(t1, 24, int) = 0;
    F(t1, 28, int) = 0;
L4:
    return t2;
}
