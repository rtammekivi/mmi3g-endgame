/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SCLList_937(int a0) __asm__("FUN_080818c4");

int SCLList_937(int a0)
{
    int t2;
    t2 = 1;
    if (!(a0 == 0))
        goto L2;
    t2 = 0;
    goto L3;
L2:
    F(a0, 12, int) = (F(a0, 12, int) & 2147483647);
L3:
    return t2;
}
