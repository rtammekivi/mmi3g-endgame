/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_0815b0b4[];
extern char s_0815b0cc[];
int FUN_08049ca4();

int SAIPSrc_1268(int a0, int a1, int a2) __asm__("FUN_0809ad50");

int SAIPSrc_1268(int a0, int a1, int a2)
{
    int t3, t4, t5, t7;
    t7 = 1;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L7;
    if ((a2 == 0))
        goto L7;
    t3 = FUN_08049ca4(a2, (int)s_0815b0b4, a2);
    if (!(t3 == 0))
        goto L6;
    t4 = F(a0, 8, int);
    if ((F(a0, 8, int) == 0))
        goto L5;
    F(a1, 52, int) = t4;
L5:
    F(a0, 8, int) = a1;
    goto L8;
L6:
    t5 = FUN_08049ca4(a2, (int)s_0815b0cc);
    if ((t5 == 0)) {
        t7 = 10;
        goto L8;
    }
L7:
    t7 = 3;
L8:
    return t7;
}
