/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804948c();

int SCLList_933(void) __asm__("FUN_080817bc");

int SCLList_933(void)
{
    int t1;
    t1 = FUN_0804948c(8);
    if ((t1 == 0))
        goto L2;
    F(t1, 4, int) = 0;
    F(t1, 0, int) = 0;
L2:
    return t1;
}
