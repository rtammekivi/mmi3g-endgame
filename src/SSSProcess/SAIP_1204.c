/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049c88();

int SAIP_1204(int a0, int a1) __asm__("FUN_08098ad0");

int SAIP_1204(int a0, int a1)
{
    int t3, t4, t5;
    t5 = 1;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L3;
    t3 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L3;
    t4 = FUN_08049c88(t3);
    if ((t4 == 0))
        goto L4;
L3:
    t5 = 3;
L4:
    return t5;
}
