/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2545(int a0) __asm__("FUN_0810ce14");

int DsrPhase_2545(int a0)
{
    int t2;
    if ((a0 == 0)) {
        t2 = 3;
        goto L2;
    }
    F(a0, 4, int) = F(a0, 8, int);
    t2 = 0;
L2:
    return t2;
}
