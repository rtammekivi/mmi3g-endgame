/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09471354[];
extern char d_09471358[];
extern char d_09476b08[];
extern char d_094770a4[];
extern char d_09487aa8[];
extern char d_09487b58[];
extern char d_09487e88[];
extern char d_094886fc[];
extern char d_09502430[];
extern char d_09a31390[];
extern char d_09a6b4c0[];
extern char d_09cb7b44[];
extern char d_09cd9550[];
extern char d_09cd9a14[];
extern char d_09cd9e78[];
extern char d_09cd9f68[];
extern char d_09cda09c[];
extern char d_09cda148[];
extern char d_09cda2d0[];
extern char d_09cda330[];
extern char d_09cda340[];
extern char d_09cda754[];
extern char d_09cda7b0[];
extern char d_09cda81c[];
extern char d_09cda82c[];
extern char s_0946ab2c[];
extern char s_094e15f0[];
extern char s_094f0830[];
extern char s_094f0850[];
extern char s_094f0858[];
extern char s_094f0860[];
extern char s_094f5dd8[];
extern char s_094f5dfc[];
extern char s_094f5e0c[];
extern char s_094f5e14[];
extern char s_094f5e1c[];
extern char s_094f5e30[];
extern char s_094f5e54[];
extern char s_094f6f60[];
extern char s_094f6f88[];
extern char s_094f6fbc[];
extern char s_094f6fe0[];
extern char s_094f7014[];
extern char s_094f703c[];
extern char s_094f70e0[];
extern char s_094f710c[];
extern char s_094f8b0c[];
extern char s_094f8b74[];
extern char s_094f94bc[];
extern char s_094fc524[];
int FUN_0804acc0();
int FUN_080796b0();
int FUN_0807e738();
int FUN_0808028c();
int FUN_08282790();
int FUN_0829620c();
int FUN_0829ac84();
int FUN_0829bd80();
int FUN_083434e8();
int FUN_0834c3c0();
int FUN_0845bd9c();
int FUN_08465ab4();
int FUN_08f5a4cc();
int FUN_08f7443c();
void FUN_080641d0_v() __asm__("FUN_080641d0");
void FUN_08078b38_v() __asm__("FUN_08078b38");
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079c54_v() __asm__("FUN_08079c54");
void FUN_08079d18_v() __asm__("FUN_08079d18");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_0807c07c_v() __asm__("FUN_0807c07c");
void FUN_0807e79c_v() __asm__("FUN_0807e79c");
void FUN_08082e60_v() __asm__("FUN_08082e60");
void FUN_08084cfc_v() __asm__("FUN_08084cfc");
void FUN_082ac340_v() __asm__("FUN_082ac340");
void FUN_082d2890_v() __asm__("FUN_082d2890");
void FUN_082da4e8_v() __asm__("FUN_082da4e8");
void FUN_083195e4_v() __asm__("FUN_083195e4");
void FUN_08320ed4_v() __asm__("FUN_08320ed4");
void FUN_08321cc0_v() __asm__("FUN_08321cc0");
void FUN_08322004_v() __asm__("FUN_08322004");
void FUN_08328b84_v() __asm__("FUN_08328b84");
void FUN_0832a8fc_v() __asm__("FUN_0832a8fc");
void FUN_0832a96c_v() __asm__("FUN_0832a96c");
void FUN_08365778_v() __asm__("FUN_08365778");
void FUN_0837ab64_v() __asm__("FUN_0837ab64");
void FUN_0838053c_v() __asm__("FUN_0838053c");
void FUN_083c9974_v() __asm__("FUN_083c9974");
void FUN_083c99c4_v() __asm__("FUN_083c99c4");
void FUN_083c9eac_v() __asm__("FUN_083c9eac");
void FUN_083cb028_v() __asm__("FUN_083cb028");
void FUN_083cb910_v() __asm__("FUN_083cb910");
void FUN_083d34dc_v() __asm__("FUN_083d34dc");
void FUN_083d764c_v() __asm__("FUN_083d764c");
void FUN_083dd82c_v() __asm__("FUN_083dd82c");
void FUN_083e4284_v() __asm__("FUN_083e4284");
void FUN_083e7ae4_v() __asm__("FUN_083e7ae4");
void FUN_083e8354_v() __asm__("FUN_083e8354");
void FUN_08457790_v() __asm__("FUN_08457790");
void FUN_0845bdc8_v() __asm__("FUN_0845bdc8");
void FUN_0845c308_v() __asm__("FUN_0845c308");
void FUN_08465af8_v() __asm__("FUN_08465af8");
void FUN_08465ec4_v() __asm__("FUN_08465ec4");
void FUN_08e832b0_v() __asm__("FUN_08e832b0");

int f_08296278(void *a0, void *a1) __asm__("FUN_08296278");
int f_08296278(void *a0, void *a1)
{
    int fr[17];
    int t1, t2, t3;
    t1 = FUN_0829bd80(a0, 0, (int)fr);
    if (!(t1 == 0)) {
        t3 = -1;
        goto L2;
    }
    t2 = FUN_0829620c(((int)fr + 12), a1);
    t3 = t2;
L2:
    return t3;
}

int f_082c2f1c(void *a0) __asm__("FUN_082c2f1c");
int f_082c2f1c(void *a0)
{
    int t3;
    t3 = FUN_08282790(F(F(a0, 0, int), 36, int));
    return !(t3 == 0);
}

void f_082d2994(void *a0, void *a1) __asm__("FUN_082d2994");
void f_082d2994(void *a0, void *a1)
{
    int t2, t3, t6, t9;
    if (!(a1 == F(a0, 4, int)))
        goto L3;
    t2 = F(a0, 8, int);
    t3 = FUN_0829ac84(a1, 6);
    FUN_08e832b0_v((int)d_09cb7b44, (int)s_0946ab2c, t2, t3);
    t6 = FUN_0829ac84(F(a0, 4, int), 6);
    if ((F(a0, 8, int) == t6))
        goto L3;
    t9 = FUN_0829ac84(F(a0, 4, int), 6);
    F(a0, 8, int) = t9;
    FUN_082d2890_v(a0);
    F(a0, 16, int) = (F(a0, 16, int) + 1);
L3:
    ;
}

int f_082da7e4(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_082da7e4");
int f_082da7e4(void *a0, void *a1, void *a2, void *a3)
{
    FUN_082ac340_v(a0, (int)d_09471354);
    FUN_082da4e8_v(a0, a1, a2, a3);
    if (!(a1 == 0))
        goto L2;
    FUN_082ac340_v(a0, (int)d_09471358);
L2:
    return 1;
}

int f_082e08d4(void *a0, int a1) __asm__("FUN_082e08d4");
int f_082e08d4(void *a0, int a1)
{
    int t3;
    if (((unsigned)a1 > (unsigned)23)) {
        t3 = 0;
        goto L2;
    }
    FUN_082ac340_v(a0, (int)d_09476b08);
    FUN_082ac340_v(a0, F(((int)d_094770a4 + (a1 << 2)), 0, int));
    t3 = 1;
L2:
    return t3;
}

void f_08317ec8(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08317ec8");
void f_08317ec8(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t2;
    FUN_08321cc0_v(a0, F(a1, 0, int), 0, a2);
    F(a0, 56, int) = a3;
    F(a0, 0, int) = (int)d_09487aa8;
    F(a0, 60, int) = (int)d_09a31390;
    t2 = (a0 + 64);
    F(t2, 0, int) = (int)d_09a31390;
    F(t2, 4, int) = F(a4, 0, int);
    F(t2, 8, int) = 0;
}

void f_083186e0(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_083186e0");
void f_083186e0(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    FUN_08320ed4_v(a0, a1, a2, a3, a4);
    F(a0, 0, int) = (int)d_09487b58;
    FUN_08322004_v((a0 + 20));
    F(a0, 108, int) = -1;
}

void f_0831a700(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7) __asm__("FUN_0831a700");
void f_0831a700(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7)
{
    FUN_08320ed4_v(a0, a1, a2, a3, a4);
    F(a0, 0, int) = (int)d_09487e88;
    F(a0, 20, int) = a5;
    F(a0, 24, int) = -1;
    F(a0, 28, int) = -1;
    F(a0, 32, int) = a6;
    FUN_08078b38_v((a0 + 36), a7);
}

void f_08320690(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08320690");
void f_08320690(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    FUN_08320ed4_v(a0, a1, a2, a3, (int)d_09a6b4c0);
    F(a0, 0, int) = (int)d_094886fc;
    FUN_083195e4_v((a0 + 20), a4);
}

int f_08324694(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08324694");
int f_08324694(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t3;
    t3 = ((int (*)())F(F(a0, 0, int), 20, int))(a0, a2, a1, a4, a3);
    return t3;
}

void f_08328004(void *a0) __asm__("FUN_08328004");
void f_08328004(void *a0)
{
    int t1, t2, t11, t13, t17, t26;
    t1 = F(a0, 8, int);
    if ((F(a0, 8, int) == 0)) {
        t26 = a0;
        goto L4;
    }
    t2 = ((F(t1, -4, int) << 3) + t1);
    t11 = t2;
    t13 = t1;
    t17 = a0;
L2:
    if (!(t13 == t11)) {
        t11 = (t11 - 8);
        goto L2;
    }
    FUN_0807e79c_v((t13 - 4));
    t26 = t17;
L4:
    F(t26, 8, int) = 0;
}

void f_08329464(void *a0, void *a1) __asm__("FUN_08329464");
void f_08329464(void *a0, void *a1)
{
    FUN_08328b84_v(a0);
    F(a0, 0, char) = 2;
    F(a0, 4, int) = !(a1 == 0);
}

void f_0832a98c(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_0832a98c");
void f_0832a98c(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int fr[2];
    FUN_0832a96c_v((int)fr, a1, a2, a3, a4);
    FUN_0832a8fc_v(a0, (int)fr);
}

void f_08334418(void *a0, void *a1) __asm__("FUN_08334418");
void f_08334418(void *a0, void *a1)
{
    F(a0, 8, int) = a1;
    if ((F(a0, 4, int) == 0))
        goto L3;
    if ((a1 == 0))
        goto L3;
    ((void (*)())F(F(a1, 0, int), 0, int))(a1, 0);
    ((void (*)())F(F(F(a0, 8, int), 0, int), 0, int))(F(a0, 8, int), 2);
L3:
    ;
}

int f_08343500(void) __asm__("FUN_08343500");
int f_08343500(void)
{
    int t1;
    t1 = FUN_083434e8();
    return !(t1 == -1);
}

int f_0834c460(void *a0, void *a1) __asm__("FUN_0834c460");
int f_0834c460(void *a0, void *a1)
{
    int fr[1];
    int t1;
    F((int)fr, 0, int) = F(a1, 0, int);
    t1 = FUN_0834c3c0((a0 + 312), (int)fr);
    return !(t1 == -1);
}

void f_08380564(void *a0) __asm__("FUN_08380564");
void f_08380564(void *a0)
{
    int fr[3];
    int t1, t3;
    FUN_08079758_v((int)fr, (int)d_09cd9550);
    FUN_08079d18_v((int)fr, (int)s_094e15f0);
    t1 = F(a0, 28, int);
    F((int)fr, 4, int) = 0;
    FUN_08365778_v(t1, ((int)fr + 4));
    FUN_0838053c_v(a0);
    FUN_0837ab64_v(F(a0, 20, int));
    t3 = F(a0, 28, int);
    F((int)fr, 8, int) = 1;
    FUN_08365778_v(t3, ((int)fr + 8));
    FUN_0807970c_v((int)fr);
}

void f_083bbbdc(void *a0) __asm__("FUN_083bbbdc");
void f_083bbbdc(void *a0)
{
    int fr[1];
    int t2;
    FUN_08079758_v((int)fr, (int)d_09cd9a14);
    if (!(F(a0, 52, int) == 0)) {
        t2 = (int)s_094f0850;
        goto L2;
    }
    t2 = (int)s_094f0858;
L2:
    FUN_08079ddc_v((int)fr, (int)s_094f0860, t2, F(a0, 48, int));
    if (!(F(a0, 56, int) == 0))
        goto L4;
    FUN_08084cfc_v(121, (int)s_094f0830);
    goto L5;
L4:
    F(F(a0, 56, int), 104, int) = F(a0, 52, int);
L5:
    FUN_0807970c_v((int)fr);
}

void f_083c9b88(void *a0, void *a1) __asm__("FUN_083c9b88");
void f_083c9b88(void *a0, void *a1)
{
    int fr[1];
    if ((F(a1, 0, int) == 0))
        goto L4;
    F((int)fr, 0, int) = F(a0, 400, int);
    if (!(F(a0, 312, int) == 1))
        goto L3;
    F(a0, 376, int) = 9;
    FUN_083c9974_v(a0, (a0 + 376), (int)fr);
L3:
    F(a0, 464, int) = 10;
    FUN_083c99c4_v(a0, a1, (int)fr);
    F(a0, 376, int) = 1;
    FUN_083c9974_v(a0, (a0 + 376), (int)fr);
L4:
    ;
}

void f_083c9e30(void *a0) __asm__("FUN_083c9e30");
void f_083c9e30(void *a0)
{
    int fr[2];
    F(a0, 448, int) = 2;
    F((int)fr, 0, int) = 1;
    F((int)fr, 4, int) = 2;
    FUN_083cb028_v((a0 + 8), (int)fr, ((int)fr + 4));
    FUN_083cb910_v((a0 + 316));
}

void f_083ca980(void *a0, void *a1, void *a2) __asm__("FUN_083ca980");
void f_083ca980(void *a0, void *a1, void *a2)
{
    int fr[4];
    int t1, t4;
    FUN_08079758_v((int)fr, (int)d_09cd9e78);
    t1 = FUN_080796b0((int)fr, 8);
    if ((t1 == 0))
        goto L4;
    FUN_08079ddc_v((int)fr, (int)s_094f5dd8);
    FUN_08079ddc_v((int)fr, (int)s_094f5dfc, F(a1, 0, int));
    if (!(F(a2, 0, int) == 0)) {
        t4 = (int)s_094f5e0c;
        goto L3;
    }
    t4 = (int)s_094f5e14;
L3:
    FUN_08079ddc_v((int)fr, (int)s_094f5e1c, t4);
L4:
    F((int)fr, 8, int) = 3;
    F((int)fr, 12, int) = 1;
    F((int)fr, 4, int) = 1;
    FUN_083c9eac_v(F(a0, 252, int), ((int)fr + 8), ((int)fr + 12), a1, a2, ((int)fr + 4));
    FUN_0807970c_v((int)fr);
}

void f_083caa3c(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_083caa3c");
void f_083caa3c(void *a0, void *a1, void *a2, void *a3)
{
    int fr[3];
    int t1, t4, t6;
    FUN_08079758_v((int)fr, (int)d_09cd9e78);
    t1 = FUN_080796b0((int)fr, 8);
    if ((t1 == 0))
        goto L6;
    FUN_08079ddc_v((int)fr, (int)s_094f5e30);
    FUN_08079ddc_v((int)fr, (int)s_094f5dfc, F(a1, 0, int));
    if (!(F(a2, 0, int) == 0)) {
        t4 = (int)s_094f5e0c;
        goto L3;
    }
    t4 = (int)s_094f5e14;
L3:
    FUN_08079ddc_v((int)fr, (int)s_094f5e1c, t4);
    if (!(F(a3, 0, int) == 0)) {
        t6 = (int)s_094f5e0c;
        goto L5;
    }
    t6 = (int)s_094f5e14;
L5:
    FUN_08079ddc_v((int)fr, (int)s_094f5e54, t6);
L6:
    F((int)fr, 4, int) = 4;
    F((int)fr, 8, int) = 1;
    FUN_083c9eac_v(F(a0, 252, int), ((int)fr + 4), ((int)fr + 8), a1, a2, a3);
    FUN_0807970c_v((int)fr);
}

void f_083d3780(void *a0) __asm__("FUN_083d3780");
void f_083d3780(void *a0)
{
    int fr[1];
    FUN_08079758_v((int)fr, (int)d_09cda09c);
    FUN_08079c54_v((int)fr, (int)s_094f8b0c);
    FUN_08082e60_v(0, 2, (int)s_094f8b74);
    FUN_083d34dc_v(a0, 1);
    F(a0, 1700, int) = 2;
    F(a0, 1492, int) = 8;
    FUN_083e4284_v((a0 + 156), (a0 + 1492));
    FUN_0807970c_v((int)fr);
}

void f_083d603c(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_083d603c");
void f_083d603c(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int fr[2];
    int t2;
    FUN_08079758_v((int)fr, (int)d_09cda148);
    FUN_080641d0_v((a0 + 200), a1);
    FUN_080641d0_v((a0 + 204), a2);
    F(a0, 208, int) = F(a3, 0, int);
    F(a0, 196, int) = 0;
    t2 = F(a0, 188, int);
    F(a0, 212, int) = F(a4, 0, int);
    if ((F(a0, 188, int) == 0))
        goto L2;
    FUN_08f5a4cc(t2, (a0 + 48), a1, a2);
    goto L3;
L2:
    FUN_08079c54_v((int)fr, (int)s_094f94bc);
    F((int)fr, 4, int) = 4;
    FUN_083d764c_v((a0 + 64), ((int)fr + 4));
L3:
    FUN_0807970c_v((int)fr);
}

void f_083df084(void *a0, void *a1) __asm__("FUN_083df084");
void f_083df084(void *a0, void *a1)
{
    int fr[1];
    int t2, t3, t4;
    FUN_08079758_v((int)fr, (int)d_09cda754);
    t2 = FUN_08f7443c(F(a1, 0, int));
    FUN_08079ddc_v((int)fr, (int)s_094fc524, t2);
    t3 = F(a0, 232, int);
    t4 = FUN_0807e738(40);
    if ((t4 == 0))
        goto L2;
    FUN_083e8354_v(t4, F(a1, 0, int));
L2:
    FUN_083dd82c_v(t3, t4);
    FUN_0807970c_v((int)fr);
}

int f_083e07bc(void) __asm__("FUN_083e07bc");
int f_083e07bc(void)
{
    int fr[1];
    int t1, t3;
    F((int)fr, 0, int) = 0;
    FUN_0807c07c_v((int)d_09cda340, (int)d_09cda330, (int)fr);
    t1 = !(F((int)fr, 0, int) == 0);
    t3 = FUN_0845bd9c((F((int)d_09cda2d0, 0, int) + 17));
    FUN_0845c308_v(t3, t1);
    FUN_0845bdc8_v(t3);
    return 0;
}

int f_083e696c(void) __asm__("FUN_083e696c");
int f_083e696c(void)
{
    int fr[1];
    int t2;
    FUN_0807c07c_v((int)d_09cda82c, (int)d_09cda81c, (int)fr);
    t2 = FUN_08465ab4((F((int)d_09cda7b0, 0, int) + 17));
    if ((t2 == 0))
        goto L2;
    FUN_08465ec4_v(t2, !(F((int)fr, 0, int) == 0));
    FUN_08465af8_v(t2);
L2:
    return 0;
}

void f_083e7b00(void *a0, void *a1, void *a2, void *a3, char a4) __asm__("FUN_083e7b00");
void f_083e7b00(void *a0, void *a1, void *a2, void *a3, char a4)
{
    int fr[3];
    F((int)fr, 1, char) = a2;
    F((int)fr, 8, char) = a4;
    F((int)fr, 0, char) = a1;
    F((int)fr, 4, int) = a3;
    FUN_083e7ae4_v((a0 + 4), (int)fr);
}

void f_083f435c(void *a0, void *a1, void *a2) __asm__("FUN_083f435c");
void f_083f435c(void *a0, void *a1, void *a2)
{
    FUN_08457790_v(a0);
    F(a0, 0, int) = (int)d_09502430;
    F(a0, 324, int) = a1;
    FUN_08078b38_v((a0 + 328), a2);
}
