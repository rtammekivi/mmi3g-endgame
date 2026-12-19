/* asmtree-cflags: -gcc=3.3 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_095abb44[];
extern char d_095abb48[];
extern char d_096ef270[];
extern char d_0986de98[];
extern char d_0996f2ec[];
extern char d_0997f888[];
extern char d_099fc16c[];
extern char d_09a00d7c[];
extern char d_09a00dc4[];
extern char d_09a5b6a4[];
extern char d_09a5bda4[];
extern char d_09a5cba0[];
extern char d_09a5cbbb[];
extern char d_09a5f2e8[];
extern char d_09c9a280[];
extern char d_09cb3f5c[];
extern char d_09cb8dc8[];
extern char d_09cb8dca[];
extern char d_09ce33f0[];
extern char d_09d22c10[];
extern char d_09d83644[];
extern char s_0948919c[];
extern char s_095abb3c[];
extern char s_095abb4c[];
extern char s_09849624[];
extern char s_0984962c[];
extern char s_09882340[];
extern char s_0996f4dc[];
extern char s_0996f4f0[];
extern char s_0996f504[];
extern char s_099efb00[];
extern char s_099efb1c[];
int FUN_0807d6b4();
int FUN_0807d92c();
int FUN_0807e414();
int FUN_0807e738();
int FUN_0808cde8();
int FUN_0809d2f4();
int FUN_0809d9d8();
int FUN_0818c118();
int FUN_081a8c54();
int FUN_081fbdb8();
int FUN_08252518();
int FUN_08263124();
int FUN_082a6490();
int FUN_082a7c44();
int FUN_0851b6ec();
int FUN_086e85c4();
int FUN_086ec84c();
int FUN_08847fd8();
int FUN_08848348();
int FUN_0896cbc0();
int FUN_08c5c738();
int FUN_08c68130();
int FUN_08c68b04();
int FUN_08c7bd84();
int FUN_08c7bdbc();
int FUN_08c7c47a();
int FUN_08d07404();
int FUN_08d0e108();
int FUN_08e66fe0();
int FUN_08e6ee10();
int FUN_08eb3aa4();
int FUN_08fd51c8();
int FUN_08fd6760();
int FUN_08fd67a4();
int FUN_09038c08();
int FUN_091e43c6();
void FUN_0805f374_v() __asm__("FUN_0805f374");
void FUN_08077774_v() __asm__("FUN_08077774");
void FUN_08078040_v() __asm__("FUN_08078040");
void FUN_08078b38_v() __asm__("FUN_08078b38");
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079c54_v() __asm__("FUN_08079c54");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_0807d524_v() __asm__("FUN_0807d524");
void FUN_0807dd08_v() __asm__("FUN_0807dd08");
void FUN_0807e414_v() __asm__("FUN_0807e414");
void FUN_08084cfc_v() __asm__("FUN_08084cfc");
void FUN_0808588c_v() __asm__("FUN_0808588c");
void FUN_0808cd14_v() __asm__("FUN_0808cd14");
void FUN_0808cdc0_v() __asm__("FUN_0808cdc0");
void FUN_0809cbd0_v() __asm__("FUN_0809cbd0");
void FUN_0809cfb4_v() __asm__("FUN_0809cfb4");
void FUN_08111b6c_v() __asm__("FUN_08111b6c");
void FUN_0826abac_v() __asm__("FUN_0826abac");
void FUN_082a4740_v() __asm__("FUN_082a4740");
void FUN_082a7af8_v() __asm__("FUN_082a7af8");
void FUN_0830aa4c_v() __asm__("FUN_0830aa4c");
void FUN_0872b0e8_v() __asm__("FUN_0872b0e8");
void FUN_08967e58_v() __asm__("FUN_08967e58");
void FUN_0896ca54_v() __asm__("FUN_0896ca54");
void FUN_0896e9e8_v() __asm__("FUN_0896e9e8");
void FUN_08c68c40_v() __asm__("FUN_08c68c40");
void FUN_08e66f08_v() __asm__("FUN_08e66f08");
void FUN_08e6edda_v() __asm__("FUN_08e6edda");
void FUN_08e832b0_v() __asm__("FUN_08e832b0");
void FUN_08fd4bd4_v() __asm__("FUN_08fd4bd4");
void FUN_08fd5254_v() __asm__("FUN_08fd5254");
void FUN_09038a6c_v() __asm__("FUN_09038a6c");
void FUN_09038ca4_v() __asm__("FUN_09038ca4");
void FUN_09039004_v() __asm__("FUN_09039004");
void FUN_0929e9e8_v() __asm__("FUN_0929e9e8");
void FUN_0929fb34_v() __asm__("FUN_0929fb34");
void FUN_092a0b4c_v() __asm__("FUN_092a0b4c");
void FUN_092a6114_v() __asm__("FUN_092a6114");

int f_0826acac(int a0) __asm__("FUN_0826acac");
int f_0826acac(int a0)
{
    int t2;
    if (((((unsigned)a0 >> 1) & 1) == 0))
        goto L5;
    if (!(F((int)d_09c9a280, 0, int) == 0))
        goto L5;
    t2 = FUN_0807e738(860);
    if ((t2 == 0))
        goto L4;
    FUN_0826abac_v(t2);
L4:
    F((int)d_09c9a280, 0, int) = t2;
L5:
    return F((int)d_09c9a280, 0, int);
}

int f_08278534(int a0) __asm__("FUN_08278534");
int f_08278534(int a0)
{
    int t1, t2, t3, t6;
    if ((a0 == 0))
        goto L2;
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) >= 0))
        goto L3;
L2:
    t6 = -1;
    goto L5;
L3:
    F(a0, 0, int) = (t1 + 1);
    t2 = FUN_08eb3aa4();
    t3 = (short)((F((t2 + (F(a0, 0, int) + F(a0, 0, int))), 24, char) << 8) | (unsigned char)F((t2 + (F(a0, 0, int) + F(a0, 0, int))), 25, char));
    t6 = t3;
    if (!((short)((F((t2 + (F(a0, 0, int) + F(a0, 0, int))), 24, char) << 8) | (unsigned char)F((t2 + (F(a0, 0, int) + F(a0, 0, int))), 25, char)) == -1))
        goto L5;
    F(a0, 0, int) = t3;
    t6 = t3;
L5:
    return t6;
}

int f_082a4d14(int a0, int a1) __asm__("FUN_082a4d14");
int f_082a4d14(int a0, int a1)
{
    if (((((unsigned)a0 >> 1) & 1) == 0))
        goto L2;
    F((int)d_09cb8dca, 0, short) = a1;
L2:
    return (((unsigned)a0 >> 1) & 1);
}

int f_082a4d58(int a0, int a1) __asm__("FUN_082a4d58");
int f_082a4d58(int a0, int a1)
{
    if (((((unsigned)a0 >> 1) & 1) == 0))
        goto L2;
    F((int)d_09cb8dc8, 0, short) = a1;
L2:
    return (((unsigned)a0 >> 1) & 1);
}

void f_082a7cf0(int a0) __asm__("FUN_082a7cf0");
void f_082a7cf0(int a0)
{
    FUN_082a4740_v();
    if (((((unsigned)a0 >> 1) & 1) == 0))
        goto L2;
    FUN_082a7c44();
    FUN_082a7af8_v(0, 1);
L2:
    if (((a0 & 1) == 0))
        goto L4;
    FUN_082a6490(7, 0);
L4:
    F((int)d_09cb3f5c, 0, char) = 0;
}

void f_082a7d4c(int a0) __asm__("FUN_082a7d4c");
void f_082a7d4c(int a0)
{
    FUN_082a4740_v();
    if (((((unsigned)a0 >> 1) & 1) == 0))
        goto L2;
    FUN_082a7c44();
    FUN_082a7af8_v(0, 1);
L2:
    if (((a0 & 1) == 0))
        goto L4;
    FUN_082a6490(8, 0);
L4:
    F((int)d_09cb3f5c, 0, char) = 0;
}

int f_082c0804(int a0, int a1) __asm__("FUN_082c0804");
int f_082c0804(int a0, int a1)
{
    int t1, t3;
    if (!(a0 == 0)) {
        t1 = a1;
        goto L2;
    }
    t1 = (short)(-a1 + 100);
L2:
    if (!(t1 > 9)) {
        t3 = 1;
        goto L18;
    }
    if (!(t1 > 15)) {
        t3 = 2;
        goto L18;
    }
    if (!(t1 > 21)) {
        t3 = 3;
        goto L18;
    }
    if (!(t1 > 28)) {
        t3 = 4;
        goto L18;
    }
    if (!(t1 > 33)) {
        t3 = 5;
        goto L18;
    }
    if (!(t1 > 40)) {
        t3 = 6;
        goto L18;
    }
    if (!(t1 > 46)) {
        t3 = 7;
        goto L18;
    }
    if (!(t1 > 53)) {
        t3 = 8;
        goto L18;
    }
    if (!(t1 > 60)) {
        t3 = 9;
        goto L18;
    }
    if (!(t1 > 65)) {
        t3 = 10;
        goto L18;
    }
    if (!(t1 > 72)) {
        t3 = 11;
        goto L18;
    }
    if (!(t1 > 77)) {
        t3 = 12;
        goto L18;
    }
    if (!(t1 > 85)) {
        t3 = 13;
        goto L18;
    }
    if (!(t1 > 90)) {
        t3 = 14;
        goto L18;
    }
    if (!(t1 > 99)) {
        t3 = 15;
        goto L18;
    }
    t3 = 0;
L18:
    return t3;
}

int f_083269a0(int a0, int a1) __asm__("FUN_083269a0");
int f_083269a0(int a0, int a1)
{
    int fr[1];
    int t3, t6, t9;
    t3 = ((int (*)())F(F(a0, 0, int), 24, int))();
    if ((t3 == 0)) {
        t9 = 0;
        goto L5;
    }
    if ((a1 == 0)) {
        t9 = 0;
        goto L5;
    }
    t6 = ((int (*)())F(F(a0, 0, int), 28, int))(a0, (int)s_0948919c, a1);
    if ((t6 == 0))
        goto L4;
    FUN_08078040_v((int)fr, a1);
    FUN_0830aa4c_v((a0 + 60), (int)fr);
    FUN_08077774_v((int)fr);
L4:
    t9 = t6;
L5:
    return t9;
}

void f_085224ac(int a0, int a1) __asm__("FUN_085224ac");
void f_085224ac(int a0, int a1)
{
    int fr[6];
    int t1, t2, t3, t4, t5, t8;
    t1 = FUN_08c7bdbc();
    FUN_0807dd08_v((int)fr);
    if ((t1 == 0))
        goto L2;
    t2 = a1;
    t3 = t1;
    t4 = a0;
L1:
    t5 = FUN_0851b6ec(t4, t3);
    FUN_0807d6b4((int)fr, t5);
    FUN_0807d92c((t2 + 4), (int)fr);
    t8 = FUN_08c7bd84(t4, t3);
    if (!(t8 == 0)) {
        t3 = t8;
        goto L1;
    }
L2:
    FUN_0807d524_v((int)fr);
}

void f_0862f720(int a0, int a1) __asm__("FUN_0862f720");
void f_0862f720(int a0, int a1)
{
    int fr[1];
    int t1, t2;
    FUN_08079758_v((int)fr, (int)d_09ce33f0);
    if (!((a1 & 1) == 0)) {
        t1 = (int)s_095abb3c;
        goto L2;
    }
    t1 = (int)d_095abb44;
L2:
    if (!((((unsigned)a1 >> 1) & 1) == 0)) {
        t2 = (int)d_095abb48;
        goto L4;
    }
    t2 = (int)d_095abb44;
L4:
    FUN_08079ddc_v((int)fr, (int)s_095abb4c, t1, t2);
    FUN_0872b0e8_v(a0, a1);
    FUN_0807970c_v((int)fr);
}

int f_086ec984(int a0, int a1) __asm__("FUN_086ec984");
int f_086ec984(int a0, int a1)
{
    int t1, t2, t3, t4;
    t1 = FUN_086ec84c(a0, a1);
    if ((t1 == 0)) {
        t4 = -1;
        goto L2;
    }
    t2 = FUN_086e85c4(t1);
    t3 = ((t2 == 0) - 1);
    t4 = t3;
L2:
    return t4;
}

int f_0876d098(int a0, int a1) __asm__("FUN_0876d098");
int f_0876d098(int a0, int a1)
{
    int t1, t7;
    t1 = FUN_08c7c47a((a0 + 8), (a1 + 8));
    if (!(t1 == 0))
        goto L3;
    if (!(F(a0, 0, int) == F(a1, 0, int))) {
        t7 = 0;
        goto L4;
    }
    if ((F(a0, 4, int) == F(a1, 4, int))) {
        t7 = 1;
        goto L4;
    }
L3:
    t7 = 0;
L4:
    return t7;
}

int f_08849698(int a0, int a1) __asm__("FUN_08849698");
int f_08849698(int a0, int a1)
{
    int t1, t2, t4, t5, t8, t9;
    t1 = F(a0, 24, int);
    if (!(F(a0, 24, int) == 1)) {
        t9 = t1;
        goto L3;
    }
    t2 = F(a0, 28, int);
    if (!(F(a0, 28, int) == 1)) {
        t9 = t2;
        goto L3;
    }
    t4 = (a1 * 5);
    t5 = FUN_091e43c6(F(a0, 20, int));
    FUN_08847fd8(t5, (unsigned char)(t4 + 55));
    t8 = FUN_091e43c6(F(a0, 20, int));
    return FUN_08c5c738(t8, 0, 19);
L3:
    return t9;
}

int f_08849700(int a0, int a1) __asm__("FUN_08849700");
int f_08849700(int a0, int a1)
{
    int t1, t2, t4, t5, t8, t9;
    t1 = F(a0, 24, int);
    if (!(F(a0, 24, int) == 1)) {
        t9 = t1;
        goto L3;
    }
    t2 = F(a0, 28, int);
    if (!(F(a0, 28, int) == 1)) {
        t9 = t2;
        goto L3;
    }
    t4 = (a1 * 5);
    t5 = FUN_091e43c6(F(a0, 20, int));
    FUN_08848348(t5, (unsigned char)(t4 + 55));
    t8 = FUN_091e43c6(F(a0, 20, int));
    return FUN_08c5c738(t8, 0, 29);
L3:
    return t9;
}

void f_088caba0(int a0) __asm__("FUN_088caba0");
void f_088caba0(int a0)
{
    int t1, t4, t7;
    t1 = F(a0, 20, int);
    if (((F(a0, 20, int) & 1) == 0)) {
        t7 = t1;
        goto L2;
    }
    t4 = F((F((F(a0, 16, int) + F(a0, 24, int)), 0, int) + t1), -1, int);
    t7 = t4;
L2:
    ((void (*)())t7)((F(a0, 16, int) + F(a0, 24, int)));
}

int f_0896cbd8(int a0) __asm__("FUN_0896cbd8");
int f_0896cbd8(int a0)
{
    int t7, t8, t9, t12;
    F(a0, 0, int) = (int)d_096ef270;
    if (!(F(a0, 24, int) > 0)) {
        t12 = a0;
        goto L4;
    }
    t7 = a0;
L1:
    t8 = FUN_0896cbc0((t7 + 24));
    t9 = F(t8, 0, int);
    if ((F(t8, 0, int) == 0))
        goto L3;
    ((void (*)())F(F(t9, 0, int), 4, int))(t9);
L3:
    FUN_0896ca54_v((t7 + 24));
    if ((F(t7, 24, int) > 0))
        goto L1;
    t12 = t7;
L4:
    FUN_08967e58_v((t12 + 24));
    FUN_0896e9e8_v(t12);
    return FUN_0807e414(t12);
}

int f_08d07f60(int a0, int a1) __asm__("FUN_08d07f60");
int f_08d07f60(int a0, int a1)
{
    int t1;
    t1 = FUN_08d0e108();
    return FUN_08d07404(a1, F(a0, 60, int), (t1 == 2));
}

int f_08d93250(int a0) __asm__("FUN_08d93250");
int f_08d93250(int a0)
{
    int t3, t4;
    t3 = ((int (*)())F(F(a0, 0, int), 24, int))();
    if (!((t3 & 1) == 0)) {
        t4 = (int)s_09849624;
        goto L2;
    }
    t4 = (int)s_0984962c;
L2:
    return t4;
}

void f_08dc1dcc(int a0, int a1) __asm__("FUN_08dc1dcc");
void f_08dc1dcc(int a0, int a1)
{
    int t3, t5, t8;
    if (!(F(a0, 28, int) == F(a1, 28, int)))
        goto L5;
    t3 = F(a0, 20, int);
    if ((F(a0, 20, int) == 0))
        goto L5;
    if (((t3 & 1) == 0)) {
        t8 = t3;
        goto L4;
    }
    t5 = F((F((F(a0, 16, int) + F(a0, 24, int)), 0, int) + t3), -1, int);
    t8 = t5;
L4:
    ((void (*)())t8)((F(a0, 16, int) + F(a0, 24, int)));
L5:
    ;
}

void f_08dc4944(int a0, int a1) __asm__("FUN_08dc4944");
void f_08dc4944(int a0, int a1)
{
    int t3, t5, t8;
    if (!(F(a0, 28, int) == F(a1, 28, int)))
        goto L5;
    t3 = F(a0, 20, int);
    if ((F(a0, 20, int) == 0))
        goto L5;
    if (((t3 & 1) == 0)) {
        t8 = t3;
        goto L4;
    }
    t5 = F((F((F(a0, 16, int) + F(a0, 24, int)), 0, int) + t3), -1, int);
    t8 = t5;
L4:
    ((void (*)())t8)((F(a0, 16, int) + F(a0, 24, int)));
L5:
    ;
}

void f_08dc8d5c(int a0, int a1) __asm__("FUN_08dc8d5c");
void f_08dc8d5c(int a0, int a1)
{
    int t3, t5, t8;
    if (!(F(a0, 28, int) == F(a1, 28, int)))
        goto L5;
    t3 = F(a0, 20, int);
    if ((F(a0, 20, int) == 0))
        goto L5;
    if (((t3 & 1) == 0)) {
        t8 = t3;
        goto L4;
    }
    t5 = F((F((F(a0, 16, int) + F(a0, 24, int)), 0, int) + t3), -1, int);
    t8 = t5;
L4:
    ((void (*)())t8)((F(a0, 16, int) + F(a0, 24, int)));
L5:
    ;
}

void f_08dc8d98(int a0, int a1) __asm__("FUN_08dc8d98");
void f_08dc8d98(int a0, int a1)
{
    int t3, t5, t8;
    if (!(F(a0, 28, int) == F(a1, 28, int)))
        goto L5;
    t3 = F(a0, 20, int);
    if ((F(a0, 20, int) == 0))
        goto L5;
    if (((t3 & 1) == 0)) {
        t8 = t3;
        goto L4;
    }
    t5 = F((F((F(a0, 16, int) + F(a0, 24, int)), 0, int) + t3), -1, int);
    t8 = t5;
L4:
    ((void (*)())t8)((F(a0, 16, int) + F(a0, 24, int)));
L5:
    ;
}

void f_08df58d4(int a0, int a1) __asm__("FUN_08df58d4");
void f_08df58d4(int a0, int a1)
{
    int fr[11];
    int t2;
    F(a0, 0, int) = 5;
    t2 = F(a1, 4, int);
    F(a0, 4, int) = F(a1, 0, int);
    F(a0, 8, int) = t2;
    FUN_0808cd14_v((int)fr);
    FUN_0808cde8((a0 + 16), (int)fr);
    FUN_0808cdc0_v((int)fr);
}

int f_08e2e270(int a0, int a1) __asm__("FUN_08e2e270");
int f_08e2e270(int a0, int a1)
{
    int t2, t3, t4, t5, t7, t8, t9;
    F(a0, 184, int) = -1;
    t2 = F(a1, 0, int);
    t3 = FUN_081a8c54(F(a0, 144, int));
    t4 = FUN_08c68b04(t3);
    F(a0, 136, short) = t4;
    t5 = FUN_0818c118(t3, t4, (unsigned short)t2);
    if ((t5 == 0))
        goto L2;
    F(a0, 184, int) = t4;
    FUN_08c68130(t3, t4);
    t7 = F(a0, 184, int);
    t9 = t7;
    goto L3;
L2:
    FUN_08c68c40_v(t3, t4);
    t8 = F(a0, 184, int);
    t9 = t8;
L3:
    return t9;
}

void f_08e66ff8(int a0) __asm__("FUN_08e66ff8");
void f_08e66ff8(int a0)
{
    int t1, t3, t4, t5, t6, t7, t8;
    F(a0, 0, int) = (int)d_0986de98;
    t1 = FUN_08c7bdbc();
    if ((t1 == 0)) {
        t8 = a0;
        goto L4;
    }
    t3 = a0;
    t4 = t1;
L1:
    t5 = FUN_08e66fe0(t3, t4);
    t6 = F(t5, 0, int);
    if ((F(t5, 0, int) == 0))
        goto L3;
    FUN_08111b6c_v(t6);
    FUN_0807e414_v(t6);
L3:
    t7 = FUN_08c7bd84(t3, t4);
    if (!(t7 == 0)) {
        t4 = t7;
        goto L1;
    }
    t8 = t3;
L4:
    FUN_08e66f08_v(t8);
    FUN_0807e414_v(t8);
}

void f_08e6ee3c(int a0) __asm__("FUN_08e6ee3c");
void f_08e6ee3c(int a0)
{
    int t7, t8;
    if (!(F(a0, 16, int) > 0))
        goto L4;
    t7 = a0;
L1:
    t8 = FUN_08e6ee10((t7 + 16));
    if ((t8 == 0))
        goto L3;
    FUN_08e6edda_v(t8);
    FUN_0807e414_v(t8);
L3:
    if ((F(t7, 16, int) > 0))
        goto L1;
L4:
    ;
}

int f_08e7d950(int a0) __asm__("FUN_08e7d950");
int f_08e7d950(int a0)
{
    return (F((F(a0, 0, int) + F(a0, 8, int)), 0, char) == 0);
}

int f_08ea78a0(int a0) __asm__("FUN_08ea78a0");
int f_08ea78a0(int a0)
{
    int t1, t3;
    if (!(a0 == 0))
        goto L2;
    FUN_08e832b0_v((int)d_09a5b6a4, (int)s_09882340, -1, 5223);
    t3 = -1;
    goto L5;
L2:
    t1 = (((unsigned)F((int)d_09d22c10, 0, short) >> 8) & 1);
    if (((((unsigned)F((int)d_09d22c10, 0, short) >> 8) & 1) == 0))
        goto L4;
    F(a0, 0, int) = F((int)d_09a5bda4, 0, int);
    t3 = 0;
    goto L5;
L4:
    F(a0, 0, int) = t1;
    t3 = -1;
L5:
    return t3;
}

void f_08f03ffc(int a0) __asm__("FUN_08f03ffc");
void f_08f03ffc(int a0)
{
    if (((F(a0, 24, int) & 1) == 0))
        goto L2;
    FUN_081fbdb8(F(a0, 4, int), 0);
    return;
L2:
    ;
}

int f_08f475fc(int a0, int a1) __asm__("FUN_08f475fc");
int f_08f475fc(int a0, int a1)
{
    if (((a1 & 1) == 0))
        goto L2;
    return FUN_08263124(a0, a1);
L2:
    return FUN_08252518(a0);
}

void f_08f6ca60(int a0, int a1) __asm__("FUN_08f6ca60");
void f_08f6ca60(int a0, int a1)
{
    F(a0, 0, int) = F(a1, 0, int);
    F(a0, 4, int) = F(a1, 4, int);
    F(a0, 8, int) = F(a1, 8, int);
    F(a0, 12, int) = F(a1, 12, int);
    F(a0, 16, int) = F(a1, 16, int);
    FUN_08078b38_v((a0 + 20), (a1 + 20));
    F(a0, 24, char) = F(a1, 24, char);
    F(a0, 28, int) = F(a1, 28, int);
    F(a0, 32, int) = F(a1, 32, int);
    F(a0, 36, int) = F(a1, 36, int);
    F(a0, 40, int) = F(a1, 40, int);
    F(a0, 44, int) = F(a1, 44, int);
}

void f_08fd45e0(int a0, int a1) __asm__("FUN_08fd45e0");
void f_08fd45e0(int a0, int a1)
{
    F((int)d_09a5cba0, 0, int) = a0;
    if (((((unsigned)F((int)d_09a5cbbb, 0, char) >> 2) & 1) == 0))
        goto L2;
    FUN_08fd5254_v();
    FUN_08fd4bd4_v((int)s_0996f4dc, a1, a0);
    FUN_08fd51c8((int)d_0996f2ec);
    return;
L2:
    ;
}

void f_08fd4648(int a0, int a1) __asm__("FUN_08fd4648");
void f_08fd4648(int a0, int a1)
{
    if (((((unsigned)F((int)d_09a5cbbb, 0, char) >> 1) & 1) == 0))
        goto L2;
    FUN_08fd5254_v();
    FUN_08fd4bd4_v((int)s_0996f4f0, a1, a0);
    FUN_08fd51c8((int)d_0996f2ec);
    return;
L2:
    ;
}

void f_08fd46a8(int a0) __asm__("FUN_08fd46a8");
void f_08fd46a8(int a0)
{
    if (((((unsigned)F((int)d_09a5cbbb, 0, char) >> 1) & 1) == 0))
        goto L2;
    FUN_08fd5254_v();
    FUN_08fd4bd4_v((int)s_0996f504, a0);
    FUN_08fd51c8((int)d_0996f2ec);
    return;
L2:
    ;
}

int f_0903901c(int a0) __asm__("FUN_0903901c");
int f_0903901c(int a0)
{
    int t7, t8, t9, t12;
    F(a0, 0, int) = (int)d_0997f888;
    if (!(F(a0, 32, int) > 0)) {
        t12 = a0;
        goto L4;
    }
    t7 = a0;
L1:
    t8 = FUN_09038c08((t7 + 32), 0);
    t9 = F(t8, 4, int);
    if ((F(t8, 4, int) == 0))
        goto L3;
    ((void (*)())F(F(t9, 0, int), 4, int))(t9);
L3:
    FUN_09039004_v((t7 + 32), 0);
    if ((F(t7, 32, int) > 0))
        goto L1;
    t12 = t7;
L4:
    FUN_0808588c_v((t12 + 80));
    FUN_0805f374_v((t12 + 60));
    FUN_09038ca4_v((t12 + 32));
    FUN_09038a6c_v((t12 + 4));
    return FUN_0807e414(t12);
}

void f_0923fd34(int a0, int a1, int a2, int a3) __asm__("FUN_0923fd34");
void f_0923fd34(int a0, int a1, int a2, int a3)
{
    int fr[7];
    int t1, t2;
    FUN_08079758_v((int)fr, (int)d_09d83644);
    FUN_0809cbd0_v(((int)fr + 4), 0);
    t1 = FUN_0809d2f4(((int)fr + 4), (unsigned short)a1);
    if (!(t1 == 0))
        goto L2;
    FUN_08079c54_v((int)fr, (int)s_099efb00);
L2:
    t2 = FUN_0809d9d8(((int)fr + 4), a3);
    if (!(t2 == 0))
        goto L4;
    FUN_08079c54_v((int)fr, (int)s_099efb1c);
L4:
    FUN_0809cfb4_v(((int)fr + 4));
    FUN_0807970c_v((int)fr);
}

void f_09270af4(int a0) __asm__("FUN_09270af4");
void f_09270af4(int a0)
{
    int t1, t6, t7, t8, t9;
    F(a0, 0, int) = (int)d_099fc16c;
    t1 = F(a0, 32, int);
    if ((F(a0, 32, int) == 0))
        goto L2;
    ((void (*)())F(F(t1, 0, int), 4, int))(t1);
    F(a0, 32, int) = 0;
L2:
    if ((F(a0, 28, int) == 0)) {
        t9 = a0;
        goto L6;
    }
    t6 = a0;
L3:
    t7 = F(t6, 28, int);
    t8 = F(F(t6, 28, int), 60, int);
    if ((F(t6, 28, int) == 0))
        goto L5;
    FUN_0807e414_v(t7);
L5:
    F(t6, 28, int) = t8;
    if (!(t8 == 0))
        goto L3;
    t9 = t6;
L6:
    FUN_092a6114_v(t9);
    FUN_0807e414_v(t9);
}

void f_0929ea24(int a0) __asm__("FUN_0929ea24");
void f_0929ea24(int a0)
{
    int t3, t4, t5, t7;
    F(a0, 0, int) = (int)d_09a00d7c;
    F(a0, 16, int) = 0;
    FUN_0929e9e8_v();
    if ((F(a0, 28, int) == 0)) {
        t7 = a0;
        goto L6;
    }
    t3 = a0;
L1:
    t4 = F(t3, 28, int);
    t5 = F(F(t3, 28, int), 16, int);
    if ((F(t3, 28, int) == 0))
        goto L5;
    if ((F(t4, 0, int) == 0))
        goto L4;
    FUN_08084cfc_v(120, (int)d_09a00dc4);
L4:
    FUN_0807e414_v(t4);
L5:
    F(t3, 28, int) = t5;
    if (!(t5 == 0))
        goto L1;
    t7 = t3;
L6:
    FUN_0929fb34_v(t7);
    FUN_0807e414_v(t7);
}

void f_092a0c40(int a0) __asm__("FUN_092a0c40");
void f_092a0c40(int a0)
{
    int t7, t8, t9;
    F((int)d_09a5f2e8, 0, int) = a0;
    if ((F(a0, 4, int) == 0))
        goto L4;
    t7 = a0;
L1:
    t8 = F(t7, 4, int);
    t9 = F(F(t7, 4, int), 16, int);
    if ((F(t7, 4, int) == 0))
        goto L3;
    FUN_092a0b4c_v(t8);
    FUN_0807e414_v(t8);
L3:
    F(t7, 4, int) = t9;
    if (!(t9 == 0))
        goto L1;
L4:
    ;
}

int f_093b1c90(int a0, int a1) __asm__("FUN_093b1c90");
int f_093b1c90(int a0, int a1)
{
    int t1, t2, t4, t5;
    t4 = 0;
    t1 = F(a0, 60, int);
    if (!(F(a0, 60, int) == -1)) {
        t5 = t1;
        goto L6;
    }
    if ((a1 == 0)) {
        t5 = -1;
        goto L6;
    }
    t2 = FUN_08fd67a4(a1);
    if ((t2 == 0)) {
        t5 = -1;
        goto L6;
    }
    if (!(F(a0, 56, int) == -1))
        goto L5;
    t4 = 1;
L5:
    return FUN_08fd6760(a1, t4);
L6:
    return t5;
}

int f_08224868(int a0, int a1, int a2) __asm__("FUN_08224868");
int f_08224868(int a0, int a1, int a2)
{
    int t4;
    t4 = 0;
    if (((((unsigned)F(a1, 32, int) >> 26) & 1) == 0))
        goto L3;
    t4 = 0;
    if ((((((unsigned)F(a2, 32, int) >> 26) ^ 1) & 1) == 0))
        goto L3;
    t4 = 1;
L3:
    return t4;
}

int f_082248ec(int a0, int a1, int a2) __asm__("FUN_082248ec");
int f_082248ec(int a0, int a1, int a2)
{
    int t4;
    t4 = 0;
    if (((((unsigned)F(a1, 32, int) >> 27) & 1) == 0))
        goto L3;
    t4 = 0;
    if ((((((unsigned)F(a2, 32, int) >> 27) ^ 1) & 1) == 0))
        goto L3;
    t4 = 1;
L3:
    return t4;
}

void f_09292114(void *a0) __asm__("FUN_09292114");
void f_09292114(void *a0)
{
    int t1, t2, t3, t7, t8;
    t1 = F(a0, 28, int);
    if ((F(a0, 28, int) == 0))
        goto L4;
    t2 = t1;
    t3 = a0;
L1:
    t7 = F(t3, 56, int);
    if (!(F(t3, 56, int) == 0))
        goto L3;
    F(t2, 52, int) = t7;
L3:
    t8 = F(t2, 24, int);
    if (!(F(t2, 24, int) == 0)) {
        t2 = t8;
        goto L1;
    }
L4:
    ;
}

int f_0930d804(void *a0, int a1) __asm__("FUN_0930d804");
int f_0930d804(void *a0, int a1)
{
    if (((((unsigned)a1 >> 2) & 1) == 0))
        goto L2;
    F(a0, 4740, int) = 1;
L2:
    return (((unsigned)a1 >> 2) & 1);
}

int f_0820e9a8(int a0, int a1) __asm__("FUN_0820e9a8");
int f_0820e9a8(int a0, int a1)
{
    int t4;
    t4 = 0;
    if ((((((unsigned)F(a0, 20, int) >> 14) ^ 1) & 1) == 0))
        goto L3;
    t4 = 0;
    if (((((unsigned)F(a1, 20, int) >> 14) & 1) == 0))
        goto L3;
    t4 = 1;
L3:
    return t4;
}

int f_08f172f8(void *a0, void *a1) __asm__("FUN_08f172f8");
int f_08f172f8(void *a0, void *a1)
{
    int t1;
    if (!((F(a1, 4460, int) & 1) == 0)) {
        t1 = 5;
        goto L4;
    }
    if ((F(a1, 16, int) == 13)) {
        t1 = 2;
        goto L4;
    }
    if ((F(a1, 20, int) == 35)) {
        t1 = 3;
        goto L4;
    }
    t1 = 1;
L4:
    return t1;
}

int f_09274374(void *a0, void *a1) __asm__("FUN_09274374");
int f_09274374(void *a0, void *a1)
{
    int t2;
    if ((a0 == a1))
        goto L2;
    t2 = F(a1, 4, int);
    F(a0, 0, float) = F(a1, 0, float);
    F(a0, 4, int) = t2;
L2:
    return a0;
}
