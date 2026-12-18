/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049994();

int STTS_2010(int a0, int a1) __asm__("FUN_080e2c64");

int STTS_2010(int a0, int a1)
{
    int t5, t6;
    t6 = 0;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L2;
    t5 = FUN_08049994(F(a0, 0, int), F(a0, 4, int), 0, a1);
    if ((t5 == 0))
        goto L3;
L2:
    t6 = 1;
L3:
    return t6;
}

int STTS_2011(int a0, int a1) __asm__("FUN_080e2ca0");

int STTS_2011(int a0, int a1)
{
    int t5, t6;
    t6 = 0;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L2;
    t5 = FUN_08049994(F(a0, 0, int), F(a0, 4, int), 2, a1);
    if ((t5 == 0))
        goto L3;
L2:
    t6 = 1;
L3:
    return t6;
}

int STTS_2012(int a0, int a1) __asm__("FUN_080e2cdc");

int STTS_2012(int a0, int a1)
{
    int t5, t6;
    t6 = 0;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L2;
    t5 = FUN_08049994(F(a0, 0, int), F(a0, 4, int), 1, a1);
    if ((t5 == 0))
        goto L3;
L2:
    t6 = 1;
L3:
    return t6;
}
