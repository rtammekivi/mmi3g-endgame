/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SCLList_970(int a0, int a1) __asm__("FUN_080826e0");

int SCLList_970(int a0, int a1)
{
    int t4;
    t4 = 1;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L2;
    if ((a1 >= 0))
        goto L3;
L2:
    t4 = 0;
    goto L4;
L3:
    F(a0, 12, int) = (-2147483648 | a1);
L4:
    return t4;
}
