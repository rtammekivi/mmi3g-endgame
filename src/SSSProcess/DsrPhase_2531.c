/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048168();

int DsrPhase_2531(void) __asm__("FUN_0810c504");

int DsrPhase_2531(void)
{
    int t1, t2;
    t1 = FUN_08048168(1, 52);
    if ((t1 == 0)) {
        t2 = 0;
        goto L2;
    }
    t2 = t1;
L2:
    return t2;
}
