/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049a90();
int FUN_08114410();
void FUN_08049a90_v() __asm__("FUN_08049a90");
void FUN_08114410_v() __asm__("FUN_08114410");

void DsrPhase_2602(int a0) __asm__("FUN_0810f534");

void DsrPhase_2602(int a0)
{
    int t3, t6;
    if ((F(a0, 96, int) == 0))
        goto L2;
    F(a0, 96, int) = 0;
L2:
    t3 = F(a0, 100, int);
    if ((F(a0, 100, int) == 0))
        goto L4;
    FUN_08049a90_v(t3);
    F(a0, 100, int) = 0;
L4:
    t6 = F(a0, 104, int);
    if ((F(a0, 104, int) == 0))
        goto L6;
    FUN_08049a90_v(t6);
    F(a0, 104, int) = 0;
L6:
    if ((F(a0, 64, int) == 0))
        goto L8;
    FUN_08114410_v(a0);
    F(a0, 64, int) = 0;
L8:
    ;
}
