/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SCLList_1130(int a0, int a1) __asm__("FUN_08092624");

int SCLList_1130(int a0, int a1)
{
    int t2, t4;
    t4 = 0;
    if (!(a0 == 0))
        goto L2;
    t4 = 3;
    goto L8;
L2:
    if ((a1 == 0))
        goto L4;
    if ((F(a1, 0, int) == 0))
        goto L5;
L4:
    t4 = 1;
    goto L8;
L5:
    t2 = F(a0, 52, int);
    if (!(F(a0, 52, int) == 0))
        goto L7;
    t4 = 7;
    goto L8;
L7:
    F(a1, 0, int) = t2;
L8:
    return t4;
}
