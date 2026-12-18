/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049c18();

int STTS_2014(int a0) __asm__("FUN_080e2db0");

int STTS_2014(int a0)
{
    int t3, t4;
    t4 = 0;
    if ((a0 == 0))
        goto L2;
    t3 = FUN_08049c18(F(a0, 0, int), F(a0, 4, int));
    if ((t3 == 0))
        goto L3;
L2:
    t4 = 1;
L3:
    return t4;
}
