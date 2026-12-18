/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SCLList_936(int a0) __asm__("FUN_080818a0");

int SCLList_936(int a0)
{
    int t1, t3;
    if ((a0 == 0))
        goto L3;
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L3;
    F(a0, 0, int) = F(t1, 4, int);
    t3 = 1;
    goto L4;
L3:
    t3 = 0;
L4:
    return t3;
}
