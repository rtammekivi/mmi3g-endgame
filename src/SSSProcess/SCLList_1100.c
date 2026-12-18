/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080480f8();
int FUN_0804aa50();

int SCLList_1100(int a0, int a1) __asm__("FUN_08090854");

int SCLList_1100(int a0, int a1)
{
    int t3, t4, t6, t7, t8;
    t8 = 0;
    if (!(a0 == 0))
        goto L2;
    t8 = 3;
    goto L10;
L2:
    if ((a1 == 0))
        goto L4;
    if ((F(a1, 0, int) == 0))
        goto L5;
L4:
    t8 = 1;
    goto L10;
L5:
    if ((F(a0, 12, int) == 0))
        goto L9;
    t3 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L9;
    t4 = FUN_080480f8(t3);
    if (!(t4 == 0))
        goto L9;
    t6 = F(a0, 0, int);
    F(a1, 0, int) = F(F(a0, 12, int), 0, int);
    t7 = FUN_0804aa50(t6);
    if ((t7 == 0))
        goto L10;
L9:
    t8 = 7;
L10:
    return t8;
}
