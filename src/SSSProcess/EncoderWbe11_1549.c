/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_081603a4[];

int EncoderWbe11_1549(int a0, int a1) __asm__("FUN_080aee18");

int EncoderWbe11_1549(int a0, int a1)
{
    int t1, t6;
    if (((unsigned)a0 > (unsigned)63))
        goto L2;
    t1 = F((135792328 + (a0 << 2)), 0, int);
    if (!(F((135792328 + (a0 << 2)), 0, int) == 0))
        goto L3;
L2:
    t6 = 1;
    goto L4;
L3:
    F(a1, 0, short) = F(t1, 0, int);
    t6 = 0;
L4:
    return t6;
}

int EncoderWbe11_1550(int a0) __asm__("FUN_080aee48");

int EncoderWbe11_1550(int a0)
{
    int t2, t6;
    if (((unsigned)a0 > (unsigned)63))
        goto L2;
    t2 = (F((135792328 + (a0 << 2)), 0, int) + 4);
    if (!(F((135792328 + (a0 << 2)), 0, int) == 0)) {
        t6 = t2;
        goto L3;
    }
L2:
    t6 = (int)s_081603a4;
L3:
    return t6;
}
