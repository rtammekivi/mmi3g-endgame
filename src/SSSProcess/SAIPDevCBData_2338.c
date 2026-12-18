/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080fe238();
void FUN_080fe238_v() __asm__("FUN_080fe238");

void SAIPDevCBData_2338(int a0, int a1) __asm__("FUN_080fd6d4");

void SAIPDevCBData_2338(int a0, int a1)
{
    int fr[1];
    F((int)fr, 0, int) = a1;
    if ((a1 == 0))
        goto L2;
    FUN_080fe238_v(F(a0, 180, int), (int)fr);
L2:
    ;
}
