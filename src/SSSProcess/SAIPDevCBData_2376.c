/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048168();

int SAIPDevCBData_2376(int a0) __asm__("FUN_08100cbc");

int SAIPDevCBData_2376(int a0)
{
    int t1, t2;
    t1 = FUN_08048168(1, 68);
    if ((t1 == 0)) {
        t2 = 0;
        goto L2;
    }
    F(t1, 0, int) = F(a0, 0, int);
    F(t1, 4, int) = F(a0, 4, int);
    F(t1, 8, int) = F(a0, 8, int);
    F(t1, 12, int) = F(a0, 12, int);
    F(t1, 16, int) = F(a0, 20, int);
    F(t1, 20, int) = F(a0, 24, int);
    F(t1, 24, int) = F(a0, 28, int);
    F(t1, 28, int) = F(a0, 32, int);
    F(t1, 32, int) = F(a0, 36, int);
    F(t1, 36, int) = F(a0, 40, int);
    F(t1, 48, int) = F(a0, 52, int);
    F(t1, 52, int) = F(a0, 56, int);
    F(t1, 56, int) = F(a0, 60, int);
    F(t1, 64, int) = F(a0, 68, int);
    F(t1, 44, int) = F(a0, 48, int);
    F(t1, 40, int) = F(a0, 44, int);
    F(t1, 60, int) = F(a0, 64, int);
    t2 = t1;
L2:
    return t2;
}
