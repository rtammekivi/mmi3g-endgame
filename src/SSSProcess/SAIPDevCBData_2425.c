/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804a6ec();
int FUN_0804aba0();
int FUN_081043d8();

int SAIPDevCBData_2425(int a0, int a1, int a2) __asm__("FUN_08104598");

int SAIPDevCBData_2425(int a0, int a1, int a2)
{
    int t2, t3, t5;
    t2 = FUN_0804a6ec(F(a0, 0, int), (a2 + 1));
    if ((t2 == 0)) {
        t5 = -5;
        goto L2;
    }
    t3 = FUN_0804aba0(t2, a1, a2);
    F(a0, 0, int) = t3;
    F((a2 + t3), 0, char) = 0;
    t5 = 0;
L2:
    return t5;
}

int SAIPDevCBData_2426(int a0, int a1) __asm__("FUN_081045e4");

int SAIPDevCBData_2426(int a0, int a1)
{
    int t1, t2, t3;
    t1 = FUN_081043d8(a0, 0, a1);
    if ((t1 == 0)) {
        t3 = 0;
        goto L2;
    }
    t2 = F(t1, 12, int);
    t3 = t2;
L2:
    return t3;
}
