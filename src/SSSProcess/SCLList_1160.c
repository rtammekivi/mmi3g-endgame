/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SCLList_1160(int a0, int a1) __asm__("FUN_08094234");

int SCLList_1160(int a0, int a1)
{
    int t2;
    t2 = 1;
    if (!(a0 == 0))
        goto L2;
    t2 = 5;
    goto L5;
L2:
    if (!(a1 == 0))
        goto L4;
    t2 = 4;
    goto L5;
L4:
    F(a1, 0, int) = F(a0, 8, int);
L5:
    return t2;
}
