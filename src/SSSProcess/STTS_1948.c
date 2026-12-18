/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_081650c8[];
extern char s_081650d0[];
int FUN_08048520();
int FUN_0804a7e8();

int STTS_1948(int a0, int a1) __asm__("FUN_080df58c");

int STTS_1948(int a0, int a1)
{
    int t4, t5, t7, t8;
    t8 = 0;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L5;
    if ((F(a1, 0, char) == 0))
        goto L5;
    t4 = F(a0, 4, int);
    if ((F(a0, 4, int) == 0))
        goto L5;
    t5 = FUN_0804a7e8(t4);
    if (!(t5 == 0))
        goto L5;
    t7 = FUN_08048520(F(a0, 4, int), (int)s_081650c8, (int)s_081650d0, a1);
    if ((t7 == 0))
        goto L6;
L5:
    t8 = 1;
L6:
    return t8;
}

int STTS_1949(int a0, int a1) __asm__("FUN_080df5f4");

int STTS_1949(int a0, int a1)
{
    int t4, t5, t7, t8;
    t8 = 0;
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L5;
    if ((F(a1, 0, char) == 0))
        goto L5;
    t4 = F(a0, 8, int);
    if ((F(a0, 8, int) == 0))
        goto L5;
    t5 = FUN_0804a7e8(t4);
    if (!(t5 == 0))
        goto L5;
    t7 = FUN_08048520(F(a0, 8, int), (int)s_081650c8, (int)s_081650d0, a1);
    if ((t7 == 0))
        goto L6;
L5:
    t8 = 1;
L6:
    return t8;
}
