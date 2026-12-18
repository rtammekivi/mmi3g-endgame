/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SCLList_1031(int a0, int a1) __asm__("FUN_080849da");

int SCLList_1031(int a0, int a1)
{
    int t6;
    if (!(((a0 == 0) | (a1 == 0)) == 0)) {
        t6 = 0;
        goto L2;
    }
    F(a1, 0, char) = F(a0, 48, char);
    t6 = 1;
L2:
    return t6;
}
