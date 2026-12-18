/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SAIP_1162(int a0, int a1) __asm__("FUN_08094274");

int SAIP_1162(int a0, int a1)
{
    int t3;
    t3 = 1;
    if (!(a0 == 0))
        goto L2;
    t3 = 5;
    goto L5;
L2:
    if (!(a1 == 0))
        goto L4;
    t3 = 4;
    goto L5;
L4:
    F(a1, 0, int) = F(a0, 160, int);
L5:
    return t3;
}
