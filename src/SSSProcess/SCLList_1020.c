/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048168();

int SCLList_1020(int a0, int a1, int a2) __asm__("FUN_080847f4");

int SCLList_1020(int a0, int a1, int a2)
{
    int t3, t4, t7;
    t7 = 1;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L3;
    if ((a2 == 0))
        goto L3;
    t3 = FUN_08048168(1, 12);
    if (!(t3 == 0))
        goto L4;
L3:
    t7 = 0;
    goto L5;
L4:
    F(t3, 4, int) = a2;
    F(t3, 8, int) = 4;
    t4 = F(a0, 8, int);
    F(t3, 0, int) = a1;
    F(a0, 16, int) = t3;
    F(a0, 8, int) = (t4 + (a2 << 2));
L5:
    return t7;
}

int SCLList_1021(int a0, int a1, int a2) __asm__("FUN_08084854");

int SCLList_1021(int a0, int a1, int a2)
{
    int t3, t8;
    t8 = 1;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L3;
    if ((a2 == 0))
        goto L3;
    t3 = F(a0, 12, int);
    if (!(F(a0, 12, int) == 0))
        goto L4;
L3:
    t8 = 0;
    goto L5;
L4:
    F(a1, 0, int) = F(t3, 0, int);
    F(a2, 0, int) = F(t3, 4, int);
L5:
    return t8;
}
