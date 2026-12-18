/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048440();
void FUN_08048440_v() __asm__("FUN_08048440");

int DsrPhase_2616(int a0) __asm__("FUN_08110278");

int DsrPhase_2616(int a0)
{
    int t1, t5;
    t1 = F(a0, 0, int);
    if (!(F(F(a0, 0, int), 44, int) == 2500000)) {
        t5 = 0;
        goto L2;
    }
    FUN_08048440_v(F(t1, 12, int), 1);
    t5 = 52867;
L2:
    return t5;
}
