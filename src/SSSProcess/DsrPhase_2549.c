/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2549(int a0) __asm__("FUN_0810cf84");

int DsrPhase_2549(int a0)
{
    int t1, t2, t3, t4, t5;
    if ((a0 == 0)) {
        t5 = 0;
        goto L3;
    }
    t1 = (F(a0, 8, int) - F(a0, 4, int));
    t2 = F(a0, 8, int);
    t3 = F(a0, 4, int);
    if ((F(a0, 8, int) >= F(a0, 4, int))) {
        t5 = t1;
        goto L3;
    }
    t4 = ((F(a0, 0, int) + t2) - t3);
    t5 = t4;
L3:
    return t5;
}
