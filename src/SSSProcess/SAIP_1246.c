/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SAIP_1246(int a0, int a1) __asm__("FUN_0809a35c");

int SAIP_1246(int a0, int a1)
{
    int t1, t3;
    t3 = 1;
    t3 = 1;
    if (!(a0 == 0))
        goto L2;
    t3 = 5;
    goto L7;
L2:
    if (!(a1 == 0))
        goto L4;
    t3 = 4;
    goto L7;
L4:
    t1 = F(a0, 12, int);
    if ((F(a0, 12, int) == 0))
        goto L6;
    F(a1, 0, int) = F(t1, 0, int);
    F(a0, 12, int) = F(t1, 4, int);
    goto L7;
L6:
    F(a1, 0, int) = t1;
L7:
    return t3;
}
