/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int STTS_1906(int a0, int a1) __asm__("FUN_080dd196");

int STTS_1906(int a0, int a1)
{
    int t1, t2, t4;
    t4 = 0;
    if ((a1 == 0))
        goto L4;
    t1 = F(a1, 0, int);
    if (!(F(a1, 0, int) == a0))
        goto L4;
    t2 = F((1028 + t1), 0, int);
    if (!(F((1028 + t1), 0, int) == 193))
        goto L4;
    if ((F(a1, 4, int) == t2))
        goto L5;
L4:
    t4 = 3;
L5:
    return t4;
}
