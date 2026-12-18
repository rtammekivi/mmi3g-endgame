/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SCLList_1023(int a0, int a1) __asm__("FUN_080848ae");

int SCLList_1023(int a0, int a1)
{
    int t3, t5;
    t5 = 1;
    t5 = 1;
    if ((((a0 == 0) | (a1 == 0)) == 0))
        goto L2;
    t5 = 0;
    goto L5;
L2:
    t3 = F(a0, 20, int);
    if (!(F(a0, 20, int) == 0))
        goto L4;
    F(a1, 0, int) = t3;
    goto L5;
L4:
    F(a1, 0, int) = 1;
L5:
    return t5;
}
