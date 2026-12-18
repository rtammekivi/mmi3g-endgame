/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048d70();
int FUN_080499b0();
int FUN_08049e64();

int ExportChannel_2045(int a0, int a1) __asm__("FUN_080e4df8");

int ExportChannel_2045(int a0, int a1)
{
    int fr[1];
    int t3, t4, t5, t6, t8;
    F((int)fr, 0, int) = -1;
    if (!(((a0 == 0) | (a1 == 0)) == 0)) {
        t8 = 0;
        goto L7;
    }
    t3 = FUN_080499b0(a1, (int)fr);
    if (!(t3 == 0))
        goto L3;
    t4 = F((int)fr, 0, int);
    if ((F((int)fr, 0, int) >= 0))
        goto L4;
L3:
    t8 = 0;
    goto L7;
L4:
    t5 = FUN_08048d70(a0, t4);
    if ((t5 == 0)) {
        t8 = 0;
        goto L7;
    }
    t6 = FUN_08049e64(a1, t5);
    if (!(t6 == 0)) {
        t8 = 0;
        goto L7;
    }
    t8 = t5;
L7:
    return t8;
}
