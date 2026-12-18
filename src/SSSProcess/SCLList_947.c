/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080480f8();
int FUN_0804aa50();

int SCLList_947(int a0, int a1) __asm__("FUN_08081ec0");

int SCLList_947(int a0, int a1)
{
    int t4, t6, t7, t8;
    if (!(((a0 == 0) | (0 >= a1)) == 0)) {
        t8 = 0;
        goto L3;
    }
    t4 = FUN_080480f8(F(a0, 0, int));
    if (!(t4 == 0)) {
        t8 = 0;
        goto L3;
    }
    F(a0, 48, int) = a1;
    t6 = FUN_0804aa50(F(a0, 0, int));
    t7 = (t6 == 0);
    t8 = t7;
L3:
    return t8;
}

int SCLList_948(int a0, int a1) __asm__("FUN_08081f0c");

int SCLList_948(int a0, int a1)
{
    int t4, t6, t7, t8, t9;
    if (!(((a0 == 0) | (a1 == 0)) == 0)) {
        t9 = 0;
        goto L3;
    }
    t4 = FUN_080480f8(F(a0, 0, int));
    if (!(t4 == 0)) {
        t9 = 0;
        goto L3;
    }
    t6 = F(a0, 0, int);
    F(a1, 0, int) = F(a0, 48, int);
    t7 = FUN_0804aa50(t6);
    t8 = (t7 == 0);
    t9 = t8;
L3:
    return t9;
}
