/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804a200();
void FUN_0804a200_v() __asm__("FUN_0804a200");

void DsrPhase_2604(int a0) __asm__("FUN_0810f5fc");

void DsrPhase_2604(int a0)
{
    int t1, t3;
    if ((a0 == 0))
        goto L5;
    t1 = F(a0, 104, int);
    if ((F(a0, 104, int) == 0))
        goto L3;
    FUN_0804a200_v(t1);
L3:
    t3 = F(a0, 100, int);
    if ((F(a0, 100, int) == 0))
        goto L5;
    FUN_0804a200_v(t3);
    return;
L5:
    ;
}
