/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void DsrPhase_2662(int a0) __asm__("FUN_08112d04");

void DsrPhase_2662(int a0)
{
    if ((a0 == 0))
        goto L2;
    F(a0, 40, int) = 0;
    F(a0, 36, int) = 0;
    F(a0, 44, int) = 0;
    F(a0, 48, int) = 0;
    F(a0, 52, int) = 0;
L2:
    ;
}

void DsrPhase_2663(int a0) __asm__("FUN_08112d22");

void DsrPhase_2663(int a0)
{
    if ((a0 == 0))
        goto L2;
    F(a0, 68, int) = 0;
    F(a0, 28, int) = 0;
    F(a0, 32, int) = 0;
    F(a0, 36, int) = 0;
L2:
    ;
}
