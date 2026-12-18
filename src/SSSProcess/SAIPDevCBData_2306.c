/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080fe238();
void FUN_080fe238_v() __asm__("FUN_080fe238");

void SAIPDevCBData_2306(int a0, int a1) __asm__("FUN_080fc114");

void SAIPDevCBData_2306(int a0, int a1)
{
    if ((a1 == 0))
        goto L3;
    if ((F(a1, 0, int) == 0))
        goto L3;
    FUN_080fe238_v(F(a0, 180, int), a1);
    F(a1, 0, int) = 0;
L3:
    ;
}
