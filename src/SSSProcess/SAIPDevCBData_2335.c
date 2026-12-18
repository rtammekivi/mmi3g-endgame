/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080fd300();

int SAIPDevCBData_2335(int a0, int a1) __asm__("FUN_080fd544");

int SAIPDevCBData_2335(int a0, int a1)
{
    int t1, t2, t3;
    t1 = FUN_080fd300(a1);
    if ((t1 == -1)) {
        t3 = 0;
        goto L2;
    }
    t2 = (F(a0, 48, int) + t1);
    t3 = t2;
L2:
    return t3;
}
