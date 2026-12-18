/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080480f8();
int FUN_0804aa50();

int SAIP_1164(int a0) __asm__("FUN_080942b8");

int SAIP_1164(int a0)
{
    int t1, t2, t3;
    t3 = 1;
    if (!(a0 == 0))
        goto L2;
    t3 = 5;
    goto L5;
L2:
    t1 = F(a0, 20, int);
    if ((F(a0, 20, int) == 0))
        goto L4;
    t2 = FUN_080480f8(t1);
    if ((t2 == 0))
        goto L5;
L4:
    t3 = 3;
L5:
    return t3;
}

int SAIP_1165(int a0) __asm__("FUN_080942ec");

int SAIP_1165(int a0)
{
    int t1, t2, t3;
    t3 = 1;
    if (!(a0 == 0))
        goto L2;
    t3 = 5;
    goto L5;
L2:
    t1 = F(a0, 20, int);
    if ((F(a0, 20, int) == 0))
        goto L4;
    t2 = FUN_0804aa50(t1);
    if ((t2 == 0))
        goto L5;
L4:
    t3 = 3;
L5:
    return t3;
}
