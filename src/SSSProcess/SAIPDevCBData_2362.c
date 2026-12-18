/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char d_081809c8[];
int FUN_08049454();
int FUN_080fff84();
void FUN_08049454_v() __asm__("FUN_08049454");

int SAIPDevCBData_2362(int a0) __asm__("FUN_08100290");

int SAIPDevCBData_2362(int a0)
{
    int t1, t2;
    t1 = FUN_080fff84(a0, 0, 7, 8, 0);
    t2 = F(((a0 << 2) + (int)d_081809c8), 0, int);
    if ((F(((a0 << 2) + (int)d_081809c8), 0, int) == 0))
        goto L2;
    FUN_08049454_v(F(t2, 8, int));
    F(F(((a0 << 2) + (int)d_081809c8), 0, int), 8, int) = 0;
L2:
    FUN_08049454_v(F(((a0 << 2) + (int)d_081809c8), 0, int));
    F(((a0 << 2) + (int)d_081809c8), 0, int) = 0;
    return t1;
}
