/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_099f027c[];
extern char d_09a31390[];
extern char d_09a32f08[];
extern char d_09a3bb5c[];
extern char d_09a3bb60[];
extern char d_09a3bb68[];
extern char d_09a502f0[];
extern char d_09a50314[];
extern char d_09a5b6e4[];
extern char d_09a5c900[];
extern char d_09a5c90c[];
extern char d_09a5f9bc[];
extern char d_09a6b59c[];
extern char d_09cd9f38[];
extern char d_09cdc2cc[];
extern char d_09cfecc4[];
extern char d_09cfee98[];
extern char d_09d023e4[];
extern char d_09d02428[];
extern char d_09d026a0[];
extern char d_09d055f4[];
extern char d_09d117ac[];
extern char d_09d836c0[];
extern char d_09d836d0[];
extern char d_09d836e0[];
extern char d_09d8c520[];
extern char d_09d8c628[];
extern char d_09d94c20[];
extern char s_0940fe18[];
extern char s_0945b87c[];
extern char s_094f6ecc[];
extern char s_0951ace4[];
extern char s_096b0618[];
extern char s_096eb004[];
extern char s_096eb01c[];
extern char s_096eb07c[];
extern char s_096eb188[];
extern char s_0986efc0[];
extern char s_09875a1c[];
extern char s_0994cb9c[];
extern char s_09a18f64[];
int FUN_080491bc();
int FUN_0804929c();
int FUN_0804a4e0();
int FUN_0804acc0();
int FUN_080796b0();
int FUN_0807d6fc();
int FUN_0807e738();
int FUN_0808028c();
int FUN_080827a4();
int FUN_0808290c();
int FUN_080836a4();
int FUN_0808fa64();
int FUN_0809d03c();
int FUN_082731a4();
int FUN_08282844();
int FUN_0828288c();
int FUN_082870e8();
int FUN_0829ad48();
int FUN_084407dc();
int FUN_088eb924();
int FUN_08e76b08();
int FUN_08e85840();
int FUN_091e44de();
int FUN_091e4506();
int FUN_09383010();
int FUN_09388010();
void FUN_0804992c_v() __asm__("FUN_0804992c");
void FUN_08077774_v() __asm__("FUN_08077774");
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079b9c_v() __asm__("FUN_08079b9c");
void FUN_08079c54_v() __asm__("FUN_08079c54");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_0807a1cc_v() __asm__("FUN_0807a1cc");
void FUN_0807c6b4_v() __asm__("FUN_0807c6b4");
void FUN_0807c6cc_v() __asm__("FUN_0807c6cc");
void FUN_08084cfc_v() __asm__("FUN_08084cfc");
void FUN_08091478_v() __asm__("FUN_08091478");
void FUN_083ce040_v() __asm__("FUN_083ce040");
void FUN_083e46ec_v() __asm__("FUN_083e46ec");
void FUN_08441060_v() __asm__("FUN_08441060");
void FUN_0886f854_v() __asm__("FUN_0886f854");
void FUN_088e7dd4_v() __asm__("FUN_088e7dd4");
void FUN_08e832b0_v() __asm__("FUN_08e832b0");
void FUN_09243228_v() __asm__("FUN_09243228");

int f_08082970(int a0) __asm__("FUN_08082970");
int f_08082970(int a0)
{
    int t2, t3, t4, t5;
    t5 = 0;
    if ((F(a0, 0, int) == -1))
        goto L6;
    if ((F((int)d_09a6b59c, 0, int) == 0))
        goto L5;
    t2 = FUN_0808290c((int)d_09a6b59c, a0);
    if ((t2 == -1))
        goto L4;
    t3 = FUN_080827a4((int)d_09a6b59c, t2);
    t4 = F(t3, 4, int);
    t5 = t4;
    goto L6;
L4:
    F(a0, 0, int) = t2;
    t5 = 0;
    goto L6;
L5:
    F(a0, 0, int) = -1;
    t5 = 0;
L6:
    return t5;
}

int f_081e16d8(int a0, int a1) __asm__("FUN_081e16d8");
int f_081e16d8(int a0, int a1)
{
    int t1, t2, t4;
    t1 = F(a1, 0, int);
    t2 = t1;
    if ((F(a1, 0, int) >= 0))
        goto L2;
    FUN_08084cfc_v(1136, (int)s_0940fe18);
    t2 = 0;
L2:
    t4 = t2;
    if (!(t2 > 128))
        goto L6;
    if (!(F(a1, 0, int) > 128))
        goto L5;
    FUN_08084cfc_v(1142, (int)s_0940fe18);
L5:
    t4 = 128;
L6:
    return t4;
}

int f_0827b78c(int a0, int a1) __asm__("FUN_0827b78c");
int f_0827b78c(int a0, int a1)
{
    int t1, t3, t4, t7;
    if ((a0 == 0)) {
        t7 = 262143;
        goto L5;
    }
    t1 = FUN_08282844(a1);
    if ((t1 == 262143))
        goto L3;
    if (!((unsigned)a1 >= (unsigned)F(a0, 4, int)))
        goto L4;
L3:
    t7 = 262143;
    goto L5;
L4:
    t3 = FUN_0828288c(a1);
    t4 = FUN_08282844((t1 + 1));
    t7 = (t4 | t3);
L5:
    return t7;
}

int f_0827b7ec(int a0, int a1) __asm__("FUN_0827b7ec");
int f_0827b7ec(int a0, int a1)
{
    int t1, t3, t4, t7;
    if ((a0 == 0)) {
        t7 = 262143;
        goto L5;
    }
    t1 = FUN_08282844(a1);
    if ((t1 == 262143))
        goto L3;
    if (((unsigned)a1 > (unsigned)F(a0, 0, int)))
        goto L4;
L3:
    t7 = 262143;
    goto L5;
L4:
    t3 = FUN_0828288c(a1);
    t4 = FUN_08282844((t1 - 1));
    t7 = (t4 | t3);
L5:
    return t7;
}

int f_082885e4(int a0, int a1, int a2) __asm__("FUN_082885e4");
int f_082885e4(int a0, int a1, int a2)
{
    int fr[17];
    int t1, t2, t3;
    t1 = FUN_082731a4(a0, 1, (int)fr);
    if ((t1 == 0))
        goto L2;
    FUN_08e832b0_v((int)d_09a32f08, (int)s_0945b87c, t1, a0);
    goto L6;
L2:
    t2 = FUN_0829ad48();
    t3 = FUN_082870e8(t2);
    if ((t3 == 0))
        goto L5;
    if ((F(a1, 0, char) == a2))
        goto L5;
    FUN_0804929c((a1 + 1), a1, 255);
    F(a1, 0, char) = a2;
    F(a1, 255, char) = t1;
L5:
L6:
    return 0;
}

void f_083ce05c(int a0) __asm__("FUN_083ce05c");
void f_083ce05c(int a0)
{
    int fr[1];
    int t3;
    FUN_08079758_v((int)fr, (int)d_09cd9f38);
    if ((F(a0, 128, short) == 32767))
        goto L4;
    FUN_083ce040_v((a0 + 108));
    t3 = FUN_080836a4((unsigned short)F(a0, 128, short));
    if (!(t3 == 0))
        goto L3;
    FUN_08079c54_v((int)fr, (int)s_094f6ecc, (unsigned short)F(a0, 128, short));
L3:
    F(a0, 128, short) = 32767;
L4:
    FUN_0807970c_v((int)fr);
}

void f_08441180(int a0, int a1) __asm__("FUN_08441180");
void f_08441180(int a0, int a1)
{
    int fr[2];
    FUN_08079758_v((int)fr, (int)d_09cdc2cc);
    F((int)fr, 4, int) = (int)d_09a31390;
    FUN_0807d6fc(a1, ((int)fr + 4));
    FUN_08079ddc_v((int)fr, (int)s_0951ace4, 1024, F(a1, 16, int), (F((int)fr, 4, int) + 17));
    if ((F(a1, 16, int) == 1024))
        goto L2;
    FUN_0807a1cc_v(a1);
    FUN_08441060_v(a0, a1, 1024);
L2:
    FUN_084407dc(a0, a1);
    FUN_08077774_v(((int)fr + 4));
    FUN_0807970c_v((int)fr);
}

int f_0886bed4(int a0, int a1) __asm__("FUN_0886bed4");
int f_0886bed4(int a0, int a1)
{
    int fr[1];
    int t4, t5, t13;
    FUN_08079758_v((int)fr, (int)d_09cfecc4);
    if ((((a1 == -1) | (a1 == 1)) == 0))
        goto L3;
    t4 = FUN_091e4506(F(a0, 24, int));
    t5 = FUN_0809d03c((t4 + 496));
    if (((unsigned char)t5 == 0))
        goto L3;
    ((void (*)())F(F(F(a0, 16, int), 0, int), 144, int))(F(a0, 16, int), (int)d_09a3bb60);
    F((int)d_09a3bb60, 0, int) = 0;
    ((void (*)())F(F(F(a0, 16, int), 0, int), 72, int))(F(a0, 16, int), (int)d_09a3bb60);
    ((void (*)())F(F(a0, 0, int), 80, int))(a0);
    F(a0, 41, char) = (F(a0, 41, char) & 251);
    FUN_0807970c_v((int)fr);
    t13 = 0;
    goto L4;
L3:
    FUN_0807970c_v((int)fr);
    t13 = 1;
L4:
    return t13;
}

int f_0886fa30(int a0, int a1) __asm__("FUN_0886fa30");
int f_0886fa30(int a0, int a1)
{
    int fr[1];
    int t4, t5, t13;
    FUN_08079758_v((int)fr, (int)d_09cfee98);
    if ((((a1 == -1) | (a1 == 1)) == 0))
        goto L3;
    t4 = FUN_091e44de(F(a0, 24, int));
    t5 = FUN_0809d03c((t4 + 496));
    if (((unsigned char)t5 == 0))
        goto L3;
    F((int)d_09a3bb68, 0, int) = 0;
    ((void (*)())F(F(F(a0, 16, int), 0, int), 136, int))(F(a0, 16, int), (int)d_09a3bb68);
    ((void (*)())F(F(F(a0, 16, int), 0, int), 68, int))(F(a0, 16, int), (int)d_09a3bb68);
    FUN_0886f854_v(a0);
    F(a0, 40, int) = 0;
    F((int)d_09a3bb5c, 0, char) = (F((int)d_09a3bb5c, 0, char) & 254);
    FUN_0807970c_v((int)fr);
    t13 = 0;
    goto L4;
L3:
    FUN_0807970c_v((int)fr);
    t13 = 1;
L4:
    return t13;
}

int f_088e7e14(void) __asm__("FUN_088e7e14");
int f_088e7e14(void)
{
    int fr[2];
    int t2, t3;
    FUN_08079758_v((int)fr, (int)d_09d02428);
    F((int)fr, 4, int) = (int)d_09d023e4;
    FUN_0807c6b4_v((int)d_09d023e4);
    if (!(F((int)d_09a502f0, 0, int) == 0))
        goto L4;
    t2 = FUN_0807e738(92);
    if ((t2 == 0))
        goto L3;
    FUN_088e7dd4_v(t2);
L3:
    F((int)d_09a502f0, 0, int) = t2;
L4:
    t3 = F((int)d_09a502f0, 0, int);
    FUN_0807c6cc_v(F((int)fr, 4, int));
    FUN_0807970c_v((int)fr);
    return t3;
}

int f_088eb95c(int a0) __asm__("FUN_088eb95c");
int f_088eb95c(int a0)
{
    int fr[2];
    int t1, t3, t4;
    FUN_08079758_v((int)fr, (int)d_09d026a0);
    if ((F((int)d_09a50314, 0, int) == 255))
        goto L2;
    F((int)fr, 4, int) = 1;
    t1 = FUN_088eb924(((int)fr + 4));
    ((void (*)())F(F(t1, 0, int), 12, int))(t1);
L2:
    F((int)d_09a50314, 0, int) = 255;
    t3 = FUN_0808028c((a0 + 44), 1074005257, (int)d_09a50314, 4, 0, 500);
    if (!(t3 == 1))
        goto L4;
    FUN_08079ddc_v((int)fr, (int)s_096b0618);
L4:
    t4 = F(a0, 56, int);
    FUN_0807970c_v((int)fr);
    return t4;
}

void f_0895fb54(int a0, int a1, int a2) __asm__("FUN_0895fb54");
void f_0895fb54(int a0, int a1, int a2)
{
    int fr[1];
    int t1, t2;
    FUN_08079758_v((int)fr, (int)d_09d055f4);
    t1 = F(a1, 0, int);
    if ((F(a1, 0, int) == 0))
        goto L2;
    FUN_08079ddc_v((int)fr, (int)s_096eb004, t1);
    goto L5;
L2:
    FUN_08079ddc_v((int)fr, (int)s_096eb01c);
    FUN_08079ddc_v((int)fr, (int)s_096eb188);
    t2 = FUN_080796b0((int)fr, 64);
    if ((t2 == 0))
        goto L4;
    FUN_08079b9c_v((int)fr, (int)s_096eb07c, (F(a2, 0, int) + 17));
L4:
    FUN_08079ddc_v((int)fr, (int)s_096eb01c);
L5:
    FUN_0807970c_v((int)fr);
}

int f_08e76b20(void) __asm__("FUN_08e76b20");
int f_08e76b20(void)
{
    int t2, t6;
    if ((F((int)d_09d117ac, 0, int) == 0))
        goto L2;
    t2 = FUN_08e76b08((int)d_09d117ac);
    if ((F(F(t2, 0, int), 12, int) == 2))
        goto L3;
L2:
    FUN_08084cfc_v(147, (int)s_0986efc0);
L3:
    t6 = FUN_08e76b08((int)d_09d117ac);
    F(F(t6, 0, int), 12, int) = 1;
    return t6;
}

int f_08e76b70(void) __asm__("FUN_08e76b70");
int f_08e76b70(void)
{
    int t2, t6;
    if ((F((int)d_09d117ac, 0, int) == 0))
        goto L2;
    t2 = FUN_08e76b08((int)d_09d117ac);
    if ((F(F(t2, 0, int), 12, int) == 1))
        goto L3;
L2:
    FUN_08084cfc_v(140, (int)s_0986efc0);
L3:
    t6 = FUN_08e76b08((int)d_09d117ac);
    F(F(t6, 0, int), 12, int) = 2;
    return t6;
}

int f_08e85bcc(void) __asm__("FUN_08e85bcc");
int f_08e85bcc(void)
{
    int t2;
    if (!(F((int)d_09a5b6e4, 0, char) == 0))
        goto L2;
    t2 = FUN_09388010();
    FUN_08e85840((int)d_09a5b6e4, 64, (int)s_09875a1c, t2);
L2:
    return (int)d_09a5b6e4;
}

void f_08fa5190(void) __asm__("FUN_08fa5190");
void f_08fa5190(void)
{
    int t1, t2;
    t1 = (unsigned short)F((int)d_09a5c90c, 0, short);
    if (((unsigned short)F((int)d_09a5c90c, 0, short) == 32767))
        goto L4;
    t2 = FUN_080836a4(t1);
    if (!(t2 == 0))
        goto L3;
    FUN_08084cfc_v(148, (int)s_0994cb9c);
L3:
    F((int)d_09a5c90c, 0, short) = 32767;
    F((int)d_09a5c900, 0, int) = 0;
L4:
    ;
}

int f_09006518(int a0, int a1, int a2) __asm__("FUN_09006518");
int f_09006518(int a0, int a1, int a2)
{
    F(a0, 4, char) = a1;
    if (!(a2 == 0))
        goto L2;
    FUN_0808fa64(a0, 1);
L2:
    FUN_08091478_v(a0, (a0 + 5060));
    FUN_08091478_v(a0, (a0 + 5440));
    FUN_08091478_v(a0, (a0 + 5844));
    FUN_08091478_v(a0, (a0 + 6364));
    FUN_08091478_v(a0, (a0 + 6884));
    FUN_08091478_v(a0, (a0 + 7312));
    FUN_08091478_v(a0, (a0 + 7764));
    F(a0, 172, char) = 0;
    F(a0, 173, char) = 0;
    F(a0, 174, char) = 0;
    return 174;
}

void f_092435b4(int a0) __asm__("FUN_092435b4");
void f_092435b4(int a0)
{
    int fr[2];
    if (!(a0 == 0))
        goto L2;
    FUN_08084cfc_v(609, (int)d_099f027c);
    goto L5;
L2:
    F((int)fr, 0, int) = (int)d_09d836e0;
    FUN_0807c6b4_v((int)d_09d836e0);
    F((int)fr, 4, int) = a0;
    FUN_083e46ec_v((int)d_09d836c0, ((int)fr + 4));
    if (!(F((int)d_09d836c0, 0, int) == 0))
        goto L4;
    FUN_09243228_v((int)d_09d836c0);
L4:
    FUN_0807c6cc_v(F((int)fr, 0, int));
L5:
    ;
}

void f_09243630(int a0) __asm__("FUN_09243630");
void f_09243630(int a0)
{
    int fr[2];
    if (!(a0 == 0))
        goto L2;
    FUN_08084cfc_v(587, (int)d_099f027c);
    goto L5;
L2:
    F((int)fr, 0, int) = (int)d_09d836e0;
    FUN_0807c6b4_v((int)d_09d836e0);
    F((int)fr, 4, int) = a0;
    FUN_083e46ec_v((int)d_09d836d0, ((int)fr + 4));
    if (!(F((int)d_09d836d0, 0, int) == 0))
        goto L4;
    FUN_09243228_v((int)d_09d836d0);
L4:
    FUN_0807c6cc_v(F((int)fr, 0, int));
L5:
    ;
}

void f_09371818(void) __asm__("FUN_09371818");
void f_09371818(void)
{
    int fr[1];
    int t2, t9, t10, t12;
    FUN_08079758_v((int)fr, (int)d_09d8c520);
    t2 = 0;
    if (!(F((int)d_09d8c628, 0, int) == 0))
        goto L2;
    t2 = 1;
L2:
    FUN_0804992c_v((int)d_09d8c628, 1);
    if (!(t2 == 1))
        goto L5;
    t9 = FUN_0804a4e0(F(F((int)d_09a5f9bc, 0, int), 4, int), F(F((int)d_09a5f9bc, 0, int), 14, short), F(F((int)d_09a5f9bc, 0, int), 12, short), 0);
    if (!(t9 == -1))
        goto L5;
    t10 = FUN_0804acc0();
    t12 = FUN_080491bc(F(t10, 0, int));
    FUN_08079c54_v((int)fr, (int)s_09a18f64, t12);
L5:
    FUN_0807970c_v((int)fr);
}

int f_09380e80(int a0) __asm__("FUN_09380e80");
int f_09380e80(int a0)
{
    int t1, t2;
    t1 = F(a0, 96, short);
    if (!(F(a0, 96, short) > 9)) {
        t2 = 10;
        goto L3;
    }
    if ((t1 > 1000)) {
        t2 = 1000;
        goto L3;
    }
    t2 = t1;
L3:
    return t2;
}

int f_09383088(void) __asm__("FUN_09383088");
int f_09383088(void)
{
    int t1, t2, t3;
    if ((F((int)d_09d94c20, 0, short) == 0)) {
        t3 = 0;
        goto L2;
    }
    t1 = FUN_09383010((int)d_09d94c20);
    t2 = (-((t1 - 4) >= 0) & (t1 - 4));
    t3 = t2;
L2:
    return t3;
}

int f_08e7ffc2(int a0, int a1) __asm__("FUN_08e7ffc2");
int f_08e7ffc2(int a0, int a1)
{
    int t1, t2, t4, t5;
    t5 = 0;
    if ((a1 == 0))
        goto L4;
    t1 = ((unsigned char)F(a1, 0, char) - 97);
    t2 = (unsigned char)F(a1, 0, char);
    t4 = t2;
    if (((unsigned)(unsigned char)t1 > (unsigned)25))
        goto L3;
    t4 = (32 ^ t2);
L3:
    t5 = (unsigned char)t4;
L4:
    return t5;
}

int f_08e7ff96(int a0, int a1) __asm__("FUN_08e7ff96");
int f_08e7ff96(int a0, int a1)
{
    int t1, t2, t4, t5;
    t5 = 0;
    if ((a1 == 0))
        goto L4;
    t1 = ((unsigned char)F(a1, 0, char) - 65);
    t2 = (unsigned char)F(a1, 0, char);
    t4 = t2;
    if (((unsigned)(unsigned char)t1 > (unsigned)25))
        goto L3;
    t4 = (32 | t2);
L3:
    t5 = (unsigned char)t4;
L4:
    return t5;
}
