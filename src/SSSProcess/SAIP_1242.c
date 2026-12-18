/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08099e88();

int SAIP_1242(int a0) __asm__("FUN_0809a144");

int SAIP_1242(int a0)
{
    int t2, t3;
    t3 = 1;
    if (!(a0 == 0))
        goto L2;
    t3 = 5;
    goto L4;
L2:
    if ((F(a0, 8, int) == 0))
        goto L4;
    t2 = FUN_08099e88(a0);
    t3 = t2;
L4:
    return t3;
}

int SAIP_1243(int a0) __asm__("FUN_0809a16c");

int SAIP_1243(int a0)
{
    int t2;
    t2 = 1;
    if (!(a0 == 0))
        goto L2;
    t2 = 5;
    goto L3;
L2:
    F(a0, 12, int) = F(a0, 8, int);
L3:
    return t2;
}
