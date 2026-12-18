/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049a90();
void FUN_08049a90_v() __asm__("FUN_08049a90");

void DsrPhase_2699(int a0) __asm__("FUN_08114410");

void DsrPhase_2699(int a0)
{
    int t1;
    t1 = F(a0, 64, int);
    if ((F(a0, 64, int) == 0))
        goto L2;
    FUN_08049a90_v(t1);
    F(a0, 64, int) = 0;
L2:
    ;
}
