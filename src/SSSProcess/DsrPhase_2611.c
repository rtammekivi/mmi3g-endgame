/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048168();

int DsrPhase_2611(int a0) __asm__("FUN_081100b4");

int DsrPhase_2611(int a0)
{
    int t1, t2;
    t1 = FUN_08048168(240, 1);
    if ((t1 == 0)) {
        t2 = 0;
        goto L2;
    }
    F(t1, 168, int) = a0;
    F(t1, 0, int) = 0;
    F(t1, 24, int) = 0;
    F(t1, 20, int) = 0;
    F(t1, 12, int) = 0;
    F(t1, 4, int) = 0;
    F((236 + t1), 0, int) = 0;
    t2 = t1;
L2:
    return t2;
}
