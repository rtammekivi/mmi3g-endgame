/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

void DsrPhase_2550(int a0) __asm__("FUN_0810cfac");

void DsrPhase_2550(int a0)
{
    int t1;
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L2;
    FUN_08049454_v(F(t1, 12, int));
L2:
    FUN_08049454_v(F(a0, 0, int));
    F(a0, 0, int) = 0;
}
