/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
int FUN_08100e08();
void FUN_08049454_v() __asm__("FUN_08049454");
void FUN_08100e08_v() __asm__("FUN_08100e08");

void SAIPDevCBData_2380(int a0, int a1) __asm__("FUN_08100e50");

void SAIPDevCBData_2380(int a0, int a1)
{
    int t2;
    t2 = ((a1 * 28) + a0);
    if ((F(((a1 * 28) + a0), 20, int) == 0))
        goto L2;
    FUN_08100e08_v(a0);
    FUN_08049454_v(F(t2, 20, int));
    F(t2, 20, int) = 0;
L2:
    ;
}
