/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080480f8();
int FUN_0804aa50();

int SCLList_1108(int a0, int a1) __asm__("FUN_080910b0");

int SCLList_1108(int a0, int a1)
{
    int t2, t3, t5, t6, t7;
    t7 = 0;
    if (!(a0 == 0))
        goto L2;
    t7 = 3;
    goto L9;
L2:
    if ((a1 == 0))
        goto L4;
    if ((F(a1, 0, int) == 0))
        goto L5;
L4:
    t7 = 1;
    goto L9;
L5:
    t2 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L8;
    t3 = FUN_080480f8(t2);
    if (!(t3 == 0))
        goto L8;
    t5 = F(a0, 0, int);
    F(a1, 0, int) = F(a0, 36, int);
    t6 = FUN_0804aa50(t5);
    if ((t6 == 0))
        goto L9;
L8:
    t7 = 7;
L9:
    return t7;
}
