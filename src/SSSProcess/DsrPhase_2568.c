/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2568(int a0) __asm__("FUN_0810dc28");

int DsrPhase_2568(int a0)
{
    int t1;
    if (!(a0 > 4094)) {
        t1 = a0;
        goto L2;
    }
    t1 = 65536;
L2:
    return t1;
}
