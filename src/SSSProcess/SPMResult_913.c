/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SPMResult_913(int a0, int a1) __asm__("FUN_08080958");

int SPMResult_913(int a0, int a1)
{
    int t6;
    t6 = 1;
    if ((((a0 == 0) | (a1 == 0)) == 0))
        goto L2;
    t6 = 0;
    goto L3;
L2:
    F(a1, 0, int) = F(a0, 76, int);
L3:
    return t6;
}

int SPMResult_914(int a0, int a1) __asm__("FUN_08080980");

int SPMResult_914(int a0, int a1)
{
    int t4;
    t4 = 1;
    if ((((a0 == 0) | (a1 == 0)) == 0))
        goto L2;
    t4 = 0;
    goto L3;
L2:
    F(a0, 104, int) = a1;
L3:
    return t4;
}
