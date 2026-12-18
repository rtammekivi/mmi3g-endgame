/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

void DsrPhase_2514(int a0, int a1) __asm__("FUN_0810b150");

void DsrPhase_2514(int a0, int a1)
{
    int t1;
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L2;
    FUN_08049454_v(F(t1, 16, int));
    F(t1, 16, int) = 0;
    FUN_08049454_v(F(a0, 0, int));
    F(a0, 0, int) = 0;
L2:
    FUN_08049454_v(F(a1, 0, int));
    F(a1, 0, int) = 0;
}
