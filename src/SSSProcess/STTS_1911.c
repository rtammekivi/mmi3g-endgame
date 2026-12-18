/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080dd3bc();

int STTS_1911(int a0, int a1, int a2) __asm__("FUN_080dd594");

int STTS_1911(int a0, int a1, int a2)
{
    int t1;
    if ((a2 == 0))
        goto L3;
    t1 = F(a2, 0, int);
    if ((F(a2, 0, int) == 0))
        goto L4;
    FUN_080dd3bc(F(t1, 0, int), t1);
L3:
L4:
    F(a2, 0, int) = 0;
    return a0;
}
