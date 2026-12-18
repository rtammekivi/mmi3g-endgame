/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

void DsrPhase_2676(int a0) __asm__("FUN_08113498");

void DsrPhase_2676(int a0)
{
    int t1;
    t1 = F(a0, 16, int);
    if ((F(a0, 16, int) == 0))
        goto L2;
    FUN_08049454_v(t1);
    F(a0, 16, int) = 0;
L2:
    ;
}
