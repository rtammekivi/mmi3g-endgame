/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09a0f97c[];
extern char d_09d8d7f8[];
extern char s_09a012d0[];
int FUN_0807c6b4();
int FUN_0807c6cc();
int FUN_0807e738();
int FUN_08084cfc();
int FUN_092b12b4();
int FUN_092b38c4();
int FUN_0931ddb4();
int FUN_09323ad8();
int FUN_09334d4c();
int FUN_09336888();
int FUN_09346d40();
int FUN_093a10b0();
void FUN_09328990_v() __asm__("FUN_09328990");

int f_0929d77c(void *a0, void *a1) __asm__("FUN_0929d77c");
int f_0929d77c(void *a0, void *a1)
{
    int t1, t2;
    t1 = (a0 + 84);
    t2 = F(t1, 4, int);
    if (!(F(t1, 4, int) == 0))
        goto L2;
    F(t1, 0, int) = t2;
L2:
    return FUN_09346d40(t1, a1);
}

int f_0929da5c(void *a0, void *a1) __asm__("FUN_0929da5c");
int f_0929da5c(void *a0, void *a1)
{
    int t1, t2;
    t1 = (a0 + 84);
    t2 = F(t1, 4, int);
    if (!(F(t1, 4, int) == 0))
        goto L2;
    F(t1, 0, int) = t2;
L2:
    return FUN_09346d40(t1, a1);
}

void f_092a1b88(void *a0, void *a1) __asm__("FUN_092a1b88");
void f_092a1b88(void *a0, void *a1)
{
    if ((F(a0, 20, int) == a1))
        goto L3;
    F(a0, 20, int) = a1;
    if (((!(F(a0, 8, int) == 0) & !(a1 == 0)) == 0))
        goto L3;
    FUN_08084cfc(45, (int)s_09a012d0);
    return;
L3:
    ;
}

int f_0930d7e0(void *a0, int a1) __asm__("FUN_0930d7e0");
int f_0930d7e0(void *a0, int a1)
{
    F(a0, 4700, int) = (a1 > 0);
    return FUN_09323ad8((a0 + 3500), a1);
}

int f_0931bb38(void *a0, void *a1) __asm__("FUN_0931bb38");
int f_0931bb38(void *a0, void *a1)
{
    int t1;
    t1 = F(a0, 572, int);
    if ((F(a0, 572, int) == 0))
        goto L2;
    return FUN_092b12b4(t1, a1, (a0 + 644));
L2:
    return 0;
}

int f_093215d4(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_093215d4");
int f_093215d4(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1;
    t1 = FUN_0807e738(40);
    if ((t1 == 0))
        goto L2;
    FUN_09328990_v(t1, a1, a2, a3, a4);
L2:
    return FUN_0931ddb4(F(a0, 0, int), t1);
}

int f_09334e20(void *a0, void *a1) __asm__("FUN_09334e20");
int f_09334e20(void *a0, void *a1)
{
    F(a0, 0, float) = F(a1, 4, float);
    F(a0, 8, float) = F(a1, 0, float);
    F(a0, 12, float) = F(a1, 8, float);
    F(a0, 260, float) = F(a1, 12, float);
    F(a0, 264, float) = F(a1, 16, float);
    F(a0, 268, float) = F(a1, 20, float);
    return FUN_09334d4c(a0);
}

int f_09336888(void *a0, int a1) __asm__("FUN_09336888");
int f_09336888(void *a0, int a1)
{
    F(a0, 4, float) = ((float)(255 - a1) / 12.0f);
    return FUN_092b38c4(a1);
}

int f_093368c4(void *a0) __asm__("FUN_093368c4");
int f_093368c4(void *a0)
{
    F(a0, 0, int) = (int)d_09a0f97c;
    F(a0, 4, float) = 10.0f;
    F(a0, 8, int) = 0;
    F(a0, 12, float) = 0.0f;
    F(a0, 24, int) = 1;
    F(a0, 16, int) = 0;
    F(a0, 20, int) = 0;
    F(a0, 28, int) = 0;
    return FUN_09336888(a0, 192);
}

int f_093724b8(int a0) __asm__("FUN_093724b8");
int f_093724b8(int a0)
{
    return FUN_0807c6b4(((a0 << 3) + (int)d_09d8d7f8));
}

int f_093724d8(int a0) __asm__("FUN_093724d8");
int f_093724d8(int a0)
{
    return FUN_0807c6cc(((a0 << 3) + (int)d_09d8d7f8));
}

int f_093a12e0(void *a0) __asm__("FUN_093a12e0");
int f_093a12e0(void *a0)
{
    int t2, t5;
    if ((F(a0, 0, int) == 0))
        goto L4;
    t5 = 0;
    t2 = FUN_093a10b0((a0 + 12), (a0 + 1852));
    if ((t2 == 0)) {
        t5 = 0;
        goto L6;
    }
    if (!(F(a0, 2872, int) >= 0))
        goto L5;
    t5 = 1;
    goto L6;
L4:
    return FUN_093a10b0((a0 + 12), (a0 + 1852));
L5:
L6:
    return t5;
}
