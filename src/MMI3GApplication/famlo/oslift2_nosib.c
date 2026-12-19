/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_0955aa68[];
extern char d_0955c31c[];
extern char d_09a37a38[];
extern char d_09a37a3c[];
extern char d_09a37a40[];
extern char d_09a37bb8[];
extern char d_09cdfdc4[];
extern char d_09ce02d8[];
extern char d_09ce09a8[];
extern char d_09ce0ab0[];
extern char d_09ce0e14[];
extern char d_09ce1444[];
extern char d_09ce1518[];
extern char d_09ce1528[];
extern char d_09ce1538[];
extern char d_09ce15dc[];
extern char d_09ce21a8[];
extern char d_09ce21b8[];
extern char d_09ce21c8[];
extern char d_09ce21d8[];
extern char d_09ce228c[];
extern char d_09ce229c[];
extern char d_09ce22ac[];
extern char d_09ce231c[];
extern char d_09ce2340[];
extern char s_0955476c[];
extern char s_095547b0[];
extern char s_09564a8c[];
extern char s_095652bc[];
extern char s_095652f0[];
extern char s_0956532c[];
extern char s_09569798[];
extern char s_09571e9c[];
extern char s_095778f4[];
extern char s_0957b3e4[];
extern char s_09a37a34[];
int FUN_080796b0();
int FUN_0807d6b4();
int FUN_08346f6c();
int FUN_0851b704();
int FUN_08552840();
int FUN_085d645c();
int FUN_085d7c8c();
int FUN_085d7d30();
int FUN_085e6bc4();
int FUN_085e75ec();
int FUN_085e8278();
int FUN_085e8f34();
int FUN_08c7bd40();
void FUN_08066ae0_v() __asm__("FUN_08066ae0");
void FUN_080753b4_v() __asm__("FUN_080753b4");
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079b9c_v() __asm__("FUN_08079b9c");
void FUN_08079c54_v() __asm__("FUN_08079c54");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_0807c07c_v() __asm__("FUN_0807c07c");
void FUN_0807e414_v() __asm__("FUN_0807e414");
void FUN_08094afc_v() __asm__("FUN_08094afc");
void FUN_08175d48_v() __asm__("FUN_08175d48");
void FUN_08176c94_v() __asm__("FUN_08176c94");
void FUN_08551814_v() __asm__("FUN_08551814");
void FUN_08551b58_v() __asm__("FUN_08551b58");
void FUN_08551dc0_v() __asm__("FUN_08551dc0");
void FUN_08552250_v() __asm__("FUN_08552250");
void FUN_08552470_v() __asm__("FUN_08552470");
void FUN_08552a64_v() __asm__("FUN_08552a64");
void FUN_0855c6b8_v() __asm__("FUN_0855c6b8");
void FUN_0857eab4_v() __asm__("FUN_0857eab4");
void FUN_085892f4_v() __asm__("FUN_085892f4");
void FUN_0858e088_v() __asm__("FUN_0858e088");
void FUN_085d9860_v() __asm__("FUN_085d9860");
void FUN_085eb944_v() __asm__("FUN_085eb944");
void FUN_085f5564_v() __asm__("FUN_085f5564");
void FUN_085f575c_v() __asm__("FUN_085f575c");
void FUN_08d1c43c_v() __asm__("FUN_08d1c43c");
void FUN_08d1d40c_v() __asm__("FUN_08d1d40c");
void FUN_08e42018_v() __asm__("FUN_08e42018");
void FUN_09028d78_v() __asm__("FUN_09028d78");
void FUN_0905e5dc_v() __asm__("FUN_0905e5dc");

int f_0851b720(int a0, int a1, int a2) __asm__("FUN_0851b720");
int f_0851b720(int a0, int a1, int a2)
{
    int t2, t3, t4;
    t2 = FUN_08c7bd40(a0, (unsigned short)F(a1, 0, short));
    t3 = !(t2 == 0);
    t4 = FUN_0851b704(a0, a1);
    FUN_0807d6b4(t4, a2);
    return (t3 ^ 1);
}

int f_08541464(int a0) __asm__("FUN_08541464");
int f_08541464(int a0)
{
    int fr[1];
    int t1, t4, t6, t9, t10, t11, t17, t23;
    t1 = (a0 + 64);
    FUN_08079758_v((int)fr, (int)d_09cdfdc4);
    t4 = F((int)d_09a37a40, 0, int);
    t6 = F((int)d_09a37a3c, 0, int);
    t9 = ((int (*)())F(F(F(t1, 60, int), 0, int), 8, int))(F(t1, 60, int), F((int)d_09a37a40, 0, int), F((int)d_09a37a3c, 0, int));
    if (!(t9 == -1))
        goto L3;
    FUN_08079c54_v((int)fr, (int)s_0955476c, t4, t6);
    t10 = F((int)d_09a37a38, 0, int);
    t11 = F((int)s_09a37a34, 0, int);
    t17 = ((int (*)())F(F(F(t1, 60, int), 0, int), 8, int))(F(t1, 60, int), F((int)d_09a37a38, 0, int), F((int)s_09a37a34, 0, int));
    if (!(t17 == -1))
        goto L3;
    FUN_08079c54_v((int)fr, (int)s_095547b0, t10, t11);
    FUN_0807970c_v((int)fr);
    t23 = 0;
    goto L4;
L3:
    FUN_0807970c_v((int)fr);
    t23 = 1;
L4:
    return t23;
}

int f_08548038(void *a0, void *a1, void *a2) __asm__("FUN_08548038");
int f_08548038(void *a0, void *a1, void *a2)
{
    int t1, t5;
    t1 = F(a0, 328, int);
    if ((F(a0, 328, int) == 0))
        goto L3;
    if (!(F(a0, 560, int) == 0))
        goto L3;
    t5 = ((int (*)())F(F(t1, 0, int), 44, int))(t1, a1, a2);
    F(a0, 560, int) = t5;
L3:
    return F(a0, 560, int);
}

int f_0854dd48(void *a0, void *a1, void *a2) __asm__("FUN_0854dd48");
int f_0854dd48(void *a0, void *a1, void *a2)
{
    int fr[1];
    int t1, t6, t7;
    F((int)fr, 0, char) = a1;
    t1 = FUN_08346f6c((a0 + 584), (int)fr);
    t7 = 1;
    if (!(t1 == -1))
        goto L3;
    t6 = ((int (*)())F(F(F(a0, 308, int), 0, int), 16, int))(F(a0, 308, int), (unsigned char)F((int)fr, 0, char));
    t7 = t6;
    if (!(t6 == 1))
        goto L3;
    FUN_08066ae0_v((a0 + 584), (int)fr);
    t7 = t6;
L3:
    return t7;
}

void f_08552adc(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_08552adc");
void f_08552adc(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int (*fp1)();
    FUN_08e42018_v(a0, a1, a2, a3, a4, 1);
    F(a0, 0, int) = (int)d_0955aa68;
    FUN_08551814_v((a0 + 5060));
    FUN_08552a64_v((a0 + 5464));
    FUN_08551b58_v((a0 + 5828));
    FUN_08551dc0_v((a0 + 6208));
    FUN_08552250_v((a0 + 6684));
    FUN_08552470_v((a0 + 7008));
    ((void (*)())(fp1 = FUN_08552840))(a0, a1, a5);
}

void f_0855bc10(int a0) __asm__("FUN_0855bc10");
void f_0855bc10(int a0)
{
    int fr[1];
    int t1;
    t1 = (a0 + 108);
    F(a0, 0, int) = (int)d_0955c31c;
    F(t1, 0, int) = ((int)d_0955c31c + 56);
    FUN_08079758_v((int)fr, (int)d_09ce02d8);
    FUN_0807970c_v((int)fr);
    FUN_0855c6b8_v((a0 + 272));
    FUN_08d1d40c_v((a0 + 208));
    FUN_08d1c43c_v((a0 + 200));
    FUN_080753b4_v(t1);
    FUN_0905e5dc_v(a0);
    FUN_0807e414_v(a0);
}

void f_08570bbc(void *a0) __asm__("FUN_08570bbc");
void f_08570bbc(void *a0)
{
    int fr[1];
    int t2;
    FUN_08079758_v((int)fr, (int)d_09ce09a8);
    t2 = FUN_080796b0((int)fr, 64);
    if ((t2 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_09564a8c);
L2:
    FUN_09028d78_v(F(a0, 4888, int), F(a0, 4892, int), 0, 0, 0);
    F(a0, 6252, int) = 1;
    FUN_08176c94_v(F(a0, 2324, int));
    FUN_0807970c_v((int)fr);
}

void f_08572150(void *a0, void *a1) __asm__("FUN_08572150");
void f_08572150(void *a0, void *a1)
{
    int fr[2];
    int t2;
    FUN_08079758_v((int)fr, (int)d_09ce09a8);
    t2 = FUN_080796b0((int)fr, 64);
    if ((t2 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_095652bc, F(a1, 0, int));
L2:
    F((int)fr, 4, int) = 1;
    FUN_08175d48_v(F(a0, 2324, int), ((int)fr + 4), F(a1, 0, int), 0, 0, 0, 0, 0);
    FUN_0807970c_v((int)fr);
}

void f_085721d4(void *a0, void *a1) __asm__("FUN_085721d4");
void f_085721d4(void *a0, void *a1)
{
    int fr[2];
    int t2;
    FUN_08079758_v((int)fr, (int)d_09ce09a8);
    t2 = FUN_080796b0((int)fr, 64);
    if ((t2 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_095652f0, F(a1, 0, int));
L2:
    F((int)fr, 4, int) = 3;
    FUN_08175d48_v(F(a0, 2324, int), ((int)fr + 4), F(a1, 0, int), 0, 0, 0, 0, 0);
    FUN_0807970c_v((int)fr);
}

void f_08572258(void *a0, void *a1) __asm__("FUN_08572258");
void f_08572258(void *a0, void *a1)
{
    int fr[2];
    int t2, t9;
    FUN_08079758_v((int)fr, (int)d_09ce09a8);
    t2 = FUN_080796b0((int)fr, 64);
    if ((t2 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_0956532c, F(a1, 0, int));
L2:
    F((int)fr, 4, int) = 4;
    FUN_08175d48_v(F(a0, 2324, int), ((int)fr + 4), F(a1, 0, int), 4, 0, 0, 0, 1);
    F(a0, 6244, int) = F(a1, 0, int);
    t9 = F(a1, 0, int);
    if (!(F(a1, 0, int) == 0))
        goto L4;
    F(a0, 6248, int) = t9;
L4:
    FUN_0807970c_v((int)fr);
}

void f_0857eee8(void *a0, void *a1) __asm__("FUN_0857eee8");
void f_0857eee8(void *a0, void *a1)
{
    int fr[1];
    int t4;
    FUN_0857eab4_v(a0);
    FUN_08079758_v((int)fr, (int)d_09ce0ab0);
    if ((F(a0, 264, int) == 0))
        goto L4;
    t4 = FUN_080796b0((int)fr, 64);
    if ((t4 == 0))
        goto L3;
    FUN_08079b9c_v((int)fr, (int)s_09569798, a1);
L3:
    FUN_08094afc_v((a0 + 324), a1, 1);
L4:
    FUN_0807970c_v((int)fr);
}

void f_0858e390(void *a0, void *a1, void *a2) __asm__("FUN_0858e390");
void f_0858e390(void *a0, void *a1, void *a2)
{
    int fr[1];
    int t4;
    FUN_08079758_v((int)fr, (int)d_09ce0e14);
    FUN_085892f4_v(a0, (a2 == 3));
    t4 = FUN_080796b0((int)fr, 64);
    if ((t4 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_09571e9c, a2);
L2:
    FUN_0858e088_v(a0, a1, a2);
    F(a0, 312, int) = 2;
    FUN_0807970c_v((int)fr);
}

void f_0859f1d4(void *a0, void *a1) __asm__("FUN_0859f1d4");
void f_0859f1d4(void *a0, void *a1)
{
    int fr[5];
    int t1, t5, t6;
    FUN_08079758_v((int)fr, (int)d_09ce1444);
    t1 = FUN_080796b0((int)fr, 64);
    if ((t1 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_095778f4);
L2:
    if ((F(a1, 0, int) == 0))
        goto L4;
    ((void (*)())F(F(a0, 0, int), 176, int))(a0, F(a1, 0, int));
    goto L5;
L4:
    t5 = F(a1, 0, int);
    t6 = F(a0, 0, int);
    F((int)fr, 8, int) = 1;
    F((int)fr, 16, int) = 1;
    F((int)fr, 12, int) = t5;
    F((int)fr, 4, int) = t5;
    ((void (*)())F(t6, 168, int))(a0, ((int)fr + 8), ((int)fr + 12), ((int)fr + 16), ((int)fr + 4));
L5:
    FUN_0807970c_v((int)fr);
}

int f_085ac8e8(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_085ac8e8");
int f_085ac8e8(void *a0, void *a1, void *a2, void *a3)
{
    int fr[5];
    int t3, t4;
    F((int)fr, 4, int) = 0;
    F((int)fr, 8, int) = 0;
    FUN_0807c07c_v((int)d_09ce1538, (int)d_09ce1528, ((int)fr + 4));
    FUN_0807c07c_v((int)d_09ce1538, (int)d_09ce1518, ((int)fr + 8));
    FUN_08079758_v((int)fr, (int)d_09ce15dc);
    FUN_08079ddc_v((int)fr, (int)s_0957b3e4, F((int)fr, 4, int), F((int)fr, 8, int));
    t3 = F((int)d_09a37bb8, 0, int);
    t4 = F(F((int)d_09a37bb8, 0, int), 0, int);
    F((int)fr, 12, int) = !(F((int)fr, 4, int) == 0);
    F((int)fr, 16, int) = !(F((int)fr, 8, int) == 0);
    ((void (*)())F(t4, 124, int))(t3, ((int)fr + 12), ((int)fr + 16));
    FUN_0807970c_v((int)fr);
    return 0;
}

int f_085d99cc(void *a0, void *a1) __asm__("FUN_085d99cc");
int f_085d99cc(void *a0, void *a1)
{
    int t1, t2, t5, t6, t7, t9;
    t9 = 0;
    t1 = FUN_085d7d30();
    t2 = (a0 + 64);
    if (!(F(t2, 8, int) == 0))
        goto L3;
    if ((t1 >= F(a0, 0, int)))
        goto L3;
    t5 = (a0 + 76);
    t6 = FUN_085d645c(a0, t1);
    t7 = FUN_085d7c8c(t5, t6, a1);
    if ((t7 == 0))
        goto L4;
L3:
    FUN_085d9860_v(a0, t1, 1, a1);
    t9 = 1;
L4:
    return t9;
}

int f_085e6c24(void *a0, void *a1) __asm__("FUN_085e6c24");
int f_085e6c24(void *a0, void *a1)
{
    int fr[4];
    int t1, t3, t5;
    FUN_08079758_v((int)fr, (int)d_09ce2340);
    F((int)fr, 4, int) = -1;
    F((int)fr, 8, int) = -1;
    t1 = FUN_085e6bc4();
    FUN_0807c07c_v((int)d_09ce22ac, (int)d_09ce229c, ((int)fr + 4));
    FUN_0807c07c_v((int)d_09ce22ac, (int)d_09ce228c, ((int)fr + 8));
    if ((t1 == 0))
        goto L2;
    t3 = F((int)fr, 4, int);
    F((int)fr, 12, int) = F((int)fr, 8, int);
    FUN_085f575c_v(t1, t3, ((int)fr + 12));
    FUN_0807970c_v((int)fr);
    t5 = 0;
    goto L3;
L2:
    FUN_0807970c_v((int)fr);
    t5 = -1;
L3:
    return t5;
}

int f_085e6dec(void *a0, void *a1) __asm__("FUN_085e6dec");
int f_085e6dec(void *a0, void *a1)
{
    int fr[5];
    int t1, t3, t6;
    FUN_08079758_v((int)fr, (int)d_09ce231c);
    F((int)fr, 4, int) = -1;
    F((int)fr, 8, int) = -1;
    F((int)fr, 12, int) = -1;
    t1 = FUN_085e6bc4();
    FUN_0807c07c_v((int)d_09ce21d8, (int)d_09ce21c8, ((int)fr + 4));
    FUN_0807c07c_v((int)d_09ce21d8, (int)d_09ce21b8, ((int)fr + 8));
    FUN_0807c07c_v((int)d_09ce21d8, (int)d_09ce21a8, ((int)fr + 12));
    if ((t1 == 0))
        goto L2;
    t3 = F((int)fr, 8, int);
    F((int)fr, 16, int) = F((int)fr, 4, int);
    FUN_085f5564_v(t1, ((int)fr + 16), t3, F((int)fr, 12, int));
    FUN_0807970c_v((int)fr);
    t6 = 0;
    goto L3;
L2:
    FUN_0807970c_v((int)fr);
    t6 = -1;
L3:
    return t6;
}

int f_085ebab0(void *a0, void *a1) __asm__("FUN_085ebab0");
int f_085ebab0(void *a0, void *a1)
{
    int t1, t2, t5, t6, t7, t9;
    t9 = 0;
    t1 = FUN_085e8f34();
    t2 = (a0 + 64);
    if (!(F(t2, 20, int) == 0))
        goto L3;
    if ((t1 >= F(a0, 0, int)))
        goto L3;
    t5 = (a0 + 88);
    t6 = FUN_085e75ec(a0, t1);
    t7 = FUN_085e8278(t5, t6, a1);
    if ((t7 == 0))
        goto L4;
L3:
    FUN_085eb944_v(a0, t1, 1, a1);
    t9 = 1;
L4:
    return t9;
}
