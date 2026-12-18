/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
int FUN_08049e9c();
void FUN_08049454_v() __asm__("FUN_08049454");
void FUN_08049e9c_v() __asm__("FUN_08049e9c");

void DsrPhase_2680(int a0) __asm__("FUN_08113748");

void DsrPhase_2680(int a0)
{
    int t1, t3;
    t1 = F(a0, 120, int);
    if ((F(a0, 120, int) == 0))
        goto L2;
    FUN_08049e9c_v(t1);
    F(a0, 120, int) = 0;
L2:
    t3 = F(a0, 52, int);
    if ((F(a0, 52, int) == 0))
        goto L4;
    FUN_08049454_v(t3);
    F(a0, 52, int) = 0;
L4:
    ;
}
