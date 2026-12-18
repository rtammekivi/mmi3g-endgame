/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080480f8();
int FUN_0804aa50();

int SCLList_961(int a0) __asm__("FUN_08082358");

int SCLList_961(int a0)
{
    int t2, t4, t5, t6, t7;
    if ((a0 == 0)) {
        t7 = 0;
        goto L3;
    }
    t2 = FUN_080480f8(F(a0, 0, int));
    if (!(t2 == 0)) {
        t7 = 0;
        goto L3;
    }
    F(a0, 24, int) = t2;
    t4 = F(a0, 0, int);
    F(a0, 20, int) = F(a0, 4, int);
    t5 = FUN_0804aa50(t4);
    t6 = (t5 == 0);
    t7 = t6;
L3:
    return t7;
}

int SCLList_962(int a0) __asm__("FUN_08082398");

int SCLList_962(int a0)
{
    int t2, t4, t5, t6;
    if ((a0 == 0)) {
        t6 = 0;
        goto L3;
    }
    t2 = FUN_080480f8(F(a0, 0, int));
    if (!(t2 == 0)) {
        t6 = 0;
        goto L3;
    }
    F(a0, 20, int) = t2;
    F(a0, 24, int) = t2;
    t4 = FUN_0804aa50(F(a0, 0, int));
    t5 = (t4 == 0);
    t6 = t5;
L3:
    return t6;
}
