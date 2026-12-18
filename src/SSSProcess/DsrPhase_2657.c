/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

int DsrPhase_2657(int a0) __asm__("FUN_08112958");

int DsrPhase_2657(int a0)
{
    int t1, t2, t8;
    if ((a0 == 0)) {
        t8 = -2;
        goto L5;
    }
    t1 = F(a0, 8, int);
    if ((F(a0, 8, int) == 0)) {
        t8 = -2;
        goto L5;
    }
    t2 = F((17176 + t1), 0, int);
    if ((F((17176 + t1), 0, int) == 0))
        goto L4;
    FUN_08049454_v(t2);
L4:
    FUN_08049454_v(F(a0, 8, int));
    FUN_08049454_v(a0);
    t8 = 0;
L5:
    return t8;
}
