/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804948c();

int SPMResult_920(void) __asm__("FUN_08081130");

int SPMResult_920(void)
{
    int t1;
    t1 = FUN_0804948c(28);
    if ((t1 == 0))
        goto L2;
    F(t1, 4, int) = -1;
    F(t1, 24, int) = 0;
    F(t1, 0, int) = 0;
    F(t1, 16, int) = 0;
    F(t1, 20, int) = 0;
    F(t1, 8, int) = 0;
    F(t1, 12, int) = 0;
L2:
    return t1;
}

int SPMResult_921(int a0) __asm__("FUN_08081160");

int SPMResult_921(int a0)
{
    int t1;
    t1 = FUN_0804948c(12);
    if ((t1 == 0))
        goto L2;
    F(t1, 0, int) = a0;
    F(t1, 4, int) = 0;
    F(t1, 8, int) = 0;
L2:
    return t1;
}
