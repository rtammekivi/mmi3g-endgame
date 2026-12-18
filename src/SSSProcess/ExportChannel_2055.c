/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080e5abc();

int ExportChannel_2055(int a0, int a1) __asm__("FUN_080e5d38");

int ExportChannel_2055(int a0, int a1)
{
    int t1, t2;
    t1 = FUN_080e5abc(a0, a1);
    if ((t1 == 15)) {
        t2 = 13;
        goto L2;
    }
    t2 = t1;
L2:
    return t2;
}
