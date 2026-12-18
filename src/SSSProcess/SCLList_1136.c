/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048e6c();

int SCLList_1136(int a0) __asm__("FUN_08092938");

int SCLList_1136(int a0)
{
    int t1, t2, t3;
    t3 = 0;
    if (!(a0 == 0))
        goto L2;
    t3 = 3;
    goto L5;
L2:
    t1 = F(a0, 12, int);
    if ((F(a0, 12, int) == 0))
        goto L4;
    F(a0, 64, int) = 0;
    t2 = FUN_08048e6c(t1);
    if ((t2 == 0))
        goto L5;
L4:
    t3 = 7;
L5:
    return t3;
}
