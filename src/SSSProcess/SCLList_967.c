/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SCLList_967(int a0, int a1, int a2) __asm__("FUN_0808267c");

int SCLList_967(int a0, int a1, int a2)
{
    int t4;
    t4 = 1;
    if (!(((a0 == 0) | (a2 == 0)) == 0))
        goto L2;
    if ((a1 >= 0))
        goto L3;
L2:
    t4 = 0;
    goto L4;
L3:
    F(((a1 << 2) + F(a0, 0, int)), 0, int) = a2;
L4:
    return t4;
}
