/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09423988[];
extern char d_09423b38[];
extern char d_09a31870[];
extern char d_09a32f08[];
extern char d_09b9e7c4[];
extern char d_09c90930[];
extern char d_09c90980[];
extern char d_09cb7b34[];
extern char d_09cb8888[];
extern char s_093d63e4[];
extern char s_0942445c[];
extern char s_09426138[];
extern char s_0942d200[];
extern char s_09430ff4[];
extern char s_0945cad0[];
extern char s_09466c28[];
int FUN_08049718();
int FUN_080641d0();
int FUN_0806d0c8();
int FUN_0807e414();
int FUN_08096200();
int FUN_080b88c4();
int FUN_080beff8();
int FUN_080d76d8();
int FUN_080e9340();
int FUN_080f58ec();
int FUN_081225f8();
int FUN_081fecb4();
int FUN_081fed58();
int FUN_081ffd9c();
int FUN_0821b2d0();
int FUN_0822e100();
int FUN_0823109c();
int FUN_082339ac();
int FUN_08237b7c();
int FUN_0824b354();
int FUN_08254488();
int FUN_08258c3c();
int FUN_08259ca8();
int FUN_0825b424();
int FUN_0825b46c();
int FUN_0827c314();
int FUN_082a7330();
int FUN_082a7aac();
int FUN_082bca26();
int FUN_08ccaefc();
int FUN_08d2b088();
int FUN_08d2b620();
int FUN_08d2bc10();
int FUN_08d2bda0();
int FUN_08d659a0();
int FUN_08d659c8();
int FUN_08e4bc3c();
int FUN_08e832b0();
int FUN_08e8ba78();
void FUN_0806b8b0_v() __asm__("FUN_0806b8b0");
void FUN_0806b908_v() __asm__("FUN_0806b908");
void FUN_08082e60_v() __asm__("FUN_08082e60");
void FUN_0820ffac_v() __asm__("FUN_0820ffac");
void FUN_082338f4_v() __asm__("FUN_082338f4");
void FUN_08235cfc_v() __asm__("FUN_08235cfc");
void FUN_0823777c_v() __asm__("FUN_0823777c");
void FUN_0825d43c_v() __asm__("FUN_0825d43c");
void FUN_0826e684_v() __asm__("FUN_0826e684");
void FUN_082bd478_v() __asm__("FUN_082bd478");
void FUN_08d2bc6c_v() __asm__("FUN_08d2bc6c");
void FUN_08e832b0_v() __asm__("FUN_08e832b0");
void FUN_08e9e750_v() __asm__("FUN_08e9e750");

int f_0806cec4(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_0806cec4");
int f_0806cec4(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    F(a0, 0, int) = a1;
    F(a0, 4, int) = a2;
    F(a0, 8, int) = a3;
    F(a0, 12, int) = a4;
    return FUN_0806d0c8((a0 + 16), a3);
}

void f_08083dcc(void *a0) __asm__("FUN_08083dcc");
void f_08083dcc(void *a0)
{
    int t2, t4, t5, t8;
    t2 = F((int)d_09a31870, 0, int);
    if (((!(a0 == 32767) & !(a0 == 65535)) == 0))
        goto L8;
    if ((t2 == 0))
        goto L8;
    FUN_0806b8b0_v((t2 + 12));
    t4 = FUN_08096200(t2, a0);
    if ((t4 == 0))
        goto L7;
    FUN_0806b8b0_v((t4 + 136));
    t5 = F(t4, 144, int);
    if ((F(t4, 144, int) == 0))
        goto L6;
    t8 = ((int (*)())F(F(t5, 0, int), 16, int))(t5);
    if ((t8 == 0))
        goto L6;
    FUN_08082e60_v(0, 4, (int)s_093d63e4, (t4 + 4));
L6:
    FUN_0806b908_v((t4 + 136));
L7:
    FUN_0806b908_v((t2 + 12));
    return;
L8:
    ;
}

int f_080bf7e4(void *a0, void *a1) __asm__("FUN_080bf7e4");
int f_080bf7e4(void *a0, void *a1)
{
    int t1, t2, t3, t5;
    t1 = F(a0, 492, int);
    if ((F(a0, 492, int) == 0)) {
        t5 = 492;
        goto L3;
    }
    t2 = F((t1 + (F(a0, 252, int) << 4)), 0, int);
    t3 = (F(a0, 252, int) << 4);
    if ((F((t1 + (F(a0, 252, int) << 4)), 0, int) == 0)) {
        t5 = t3;
        goto L3;
    }
    return FUN_080beff8(t2, a1);
L3:
    return t5;
}

int f_080bf81c(void *a0, void *a1) __asm__("FUN_080bf81c");
int f_080bf81c(void *a0, void *a1)
{
    int t1, t2, t5;
    t1 = F(a0, 492, int);
    if ((F(a0, 492, int) == 0)) {
        t5 = 492;
        goto L3;
    }
    t2 = F(((F(a0, 252, int) << 4) + t1), 4, int);
    if ((F(((F(a0, 252, int) << 4) + t1), 4, int) == 0)) {
        t5 = 252;
        goto L3;
    }
    return FUN_080beff8(t2, a1);
L3:
    return t5;
}

int f_080e8b6c(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_080e8b6c");
int f_080e8b6c(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1;
    t1 = FUN_080f58ec((a0 + 8));
    if (!(t1 == F(a3, 0, int)))
        goto L3;
    if (!(F(a0, 0, int) == F(a4, 0, int)))
        goto L3;
    return FUN_080641d0((a0 + 132), a1);
L3:
    return t1;
}

int f_080e9178(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_080e9178");
int f_080e9178(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1;
    t1 = FUN_080f58ec((a0 + 8));
    if (!(t1 == F(a2, 0, int)))
        goto L3;
    if (!(F(a0, 0, int) == F(a4, 0, int)))
        goto L3;
    return FUN_080d76d8((a0 + 36), a1);
L3:
    return t1;
}

int f_080e935c(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_080e935c");
int f_080e935c(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1;
    t1 = FUN_080f58ec((a0 + 8));
    if (!(t1 == F(a2, 0, int)))
        goto L3;
    if (!(F(a0, 0, int) == F(a4, 0, int)))
        goto L3;
    return FUN_080e9340((a0 + 16), a1);
L3:
    return t1;
}

int f_081228d4(void *a0, void *a1, void *a2) __asm__("FUN_081228d4");
int f_081228d4(void *a0, void *a1, void *a2)
{
    int t2;
    t2 = (unsigned char)F(a1, 0, char);
    if (!((unsigned char)F(a1, 0, char) == 1))
        goto L2;
    return FUN_08d2bc10(F(a0, 756, int), (a0 + 740), a2);
L2:
    if (!(t2 == 2))
        goto L4;
    FUN_08d2bc6c_v(F(a0, 756, int));
    F(a0, 304, int) = 1;
    return FUN_081225f8(a0, 14);
L4:
    return t2;
}

int f_08122edc(void *a0) __asm__("FUN_08122edc");
int f_08122edc(void *a0)
{
    ((int (*)())148051280)((a0 + 192));
    return FUN_08d2b620(F(a0, 756, int), (a0 + 192));
}

void f_08123018(void *a0, void *a1) __asm__("FUN_08123018");
void f_08123018(void *a0, void *a1)
{
    int t1;
    t1 = (a0 + 116);
    if (((unsigned)(F(t1, 60, int) - 2) > (unsigned)1))
        goto L2;
    F(a0, 772, int) = 1;
    FUN_08d2bda0(F(a0, 756, int), (a0 + 740), a1);
    return;
L2:
    ;
}

void f_0812324c(void *a0, void *a1) __asm__("FUN_0812324c");
void f_0812324c(void *a0, void *a1)
{
    if (((unsigned)(F(a0, 60, int) - 2) > (unsigned)1))
        goto L2;
    FUN_08d2b088(F(a0, 620, int), a1);
    return;
L2:
    ;
}

int f_081b53a4(void *a0, void *a1) __asm__("FUN_081b53a4");
int f_081b53a4(void *a0, void *a1)
{
    return FUN_08e4bc3c(F(a0, 176, int), !(F(a1, 8, char) == 0));
}

int f_081fce1c(void *a0, void *a1) __asm__("FUN_081fce1c");
int f_081fce1c(void *a0, void *a1)
{
    int t3;
    if (((!(a0 == 0) & !(a1 == 0)) == 0))
        goto L2;
    t3 = FUN_081ffd9c();
    return FUN_081fecb4(t3, a0, a1);
L2:
    return 0;
}

int f_081fce68(void *a0, void *a1) __asm__("FUN_081fce68");
int f_081fce68(void *a0, void *a1)
{
    int t3;
    if (((!(a0 == 0) & !(a1 == 0)) == 0))
        goto L2;
    t3 = FUN_081ffd9c();
    return FUN_081fed58(t3, a0, a1);
L2:
    return 0;
}

void f_08210048(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08210048");
void f_08210048(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    FUN_0820ffac_v(a0, a1, 1, a4);
    FUN_08e9e750_v(a4, a3);
    if ((a2 == 0))
        goto L2;
    FUN_08e9e750_v(a4, 12289);
    return;
L2:
    ;
}

int f_0821b0fc(void *a0, int a1) __asm__("FUN_0821b0fc");
int f_0821b0fc(void *a0, int a1)
{
    return FUN_08049718((((a1 * 28) + a0) + 2268), (F(a0, 1244, int) - a1), 28, FUN_0821b2d0);
}

int f_0822a7b8(void *a0) __asm__("FUN_0822a7b8");
int f_0822a7b8(void *a0)
{
    F(a0, 0, int) = (int)d_09423988;
    if (!(F(a0, 6464, int) > 0))
        goto L2;
    FUN_08235cfc_v((int)d_09423b38, 88);
L2:
    F(a0, 900, int) = 0;
    return FUN_0807e414(a0);
}

int f_0822c3dc(void *a0) __asm__("FUN_0822c3dc");
int f_0822c3dc(void *a0)
{
    if ((F(a0, 2268, int) == 0))
        goto L2;
    return FUN_08ccaefc(a0);
L2:
    return (a0 + 2148);
}

int f_0822e258(void *a0, void *a1, void *a2, int a3, void *a4, void *a5) __asm__("FUN_0822e258");
int f_0822e258(void *a0, void *a1, void *a2, int a3, void *a4, void *a5)
{
    if ((a3 == 0))
        goto L3;
    if (((!(a4 == 0) & !(a5 == 0)) == 0))
        goto L4;
    return FUN_0822e100(a1, (F(a4, 0, int) - F(a5, 0, int)), (F(a4, 4, int) - F(a5, 4, int)), (a2 - a3));
L3:
    return FUN_08e832b0((int)d_09b9e7c4, (int)s_0942445c, a2);
L4:
    return a5;
}

int f_08233b9c(void *a0, void *a1) __asm__("FUN_08233b9c");
int f_08233b9c(void *a0, void *a1)
{
    if ((F(a0, 3160, int) == 0))
        goto L2;
    FUN_082338f4_v();
L2:
    FUN_0823109c(a0, a1);
    return FUN_082339ac(a0);
}

void f_0823792c(void *a0) __asm__("FUN_0823792c");
void f_0823792c(void *a0)
{
    int (*fp1)();
    if (!(a0 == 0))
        goto L2;
    ((void (*)())(fp1 = FUN_08e8ba78))(a0, (int)s_09426138, 293);
    return;
L2:
    FUN_0823777c_v(a0);
}

int f_08237c20(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_08237c20");
int f_08237c20(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int t1;
    t1 = FUN_08237b7c();
    if ((t1 == 0))
        goto L2;
    F(a0, 4, int) = 0;
    F(a0, 12, int) = a2;
    F(a0, 16, int) = a4;
    F(a0, 20, int) = a5;
    F(a0, 24, int) = a3;
    return FUN_080b88c4(t1, a0, a1);
L2:
    return 0;
}

int f_0824b434(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_0824b434");
int f_0824b434(void *a0, void *a1, void *a2, void *a3)
{
    if (((!(a3 == 0) & !(a2 == 0)) == 0))
        goto L3;
    if ((((((unsigned)((unsigned)F(a2, 20, int) >> 16) >> 1) & 1) & !(a0 == 0)) == 0))
        goto L3;
    return FUN_0824b354(1, a1, a2, 0);
L3:
    return 0;
}

int f_0824b478(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_0824b478");
int f_0824b478(void *a0, void *a1, void *a2, void *a3)
{
    if (((!(a3 == 0) & !(a2 == 0)) == 0))
        goto L3;
    if ((((((unsigned)((unsigned)F(a2, 20, int) >> 16) >> 1) & 1) & !(a0 == 0)) == 0))
        goto L3;
    return FUN_0824b354(3, a1, a2, 0);
L3:
    return 0;
}

int f_0825454c(int a0, void *a1) __asm__("FUN_0825454c");
int f_0825454c(int a0, void *a1)
{
    if (((unsigned)(a0 & 63) > (unsigned)63))
        goto L2;
    return FUN_08254488(a0, (9 | ((a0 & 63) << 4)), a1);
L2:
    return -11;
}

int f_08258d38(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08258d38");
int f_08258d38(void *a0, void *a1, void *a2, void *a3)
{
    int t3;
    if (((!(a0 == 0) & !(a3 == 0)) == 0))
        goto L2;
    t3 = FUN_08258c3c();
    return FUN_0825b424(t3, a1, a2);
L2:
    return 0;
}

int f_08258ddc(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08258ddc");
int f_08258ddc(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1, t2;
    if ((a0 == 0))
        goto L4;
    if ((a4 == 0))
        goto L3;
    t1 = FUN_08258c3c();
    return FUN_0825b46c(t1, a1, a2, a3);
L3:
    t2 = FUN_08258c3c();
    FUN_08259ca8(t2, a1, 1);
L4:
    return 0;
}

int f_082598f8(void *a0, void *a1, void *a2) __asm__("FUN_082598f8");
int f_082598f8(void *a0, void *a1, void *a2)
{
    int t2;
    FUN_08d659a0();
    t2 = FUN_08d659c8(a0, a2);
    if ((t2 == 0))
        goto L2;
    F(t2, 0, int) = (F(t2, 0, int) | 67108864);
L2:
    return FUN_08e832b0((int)d_09c90930, (int)s_0942d200, a1, a2);
}

void f_0825d524(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_0825d524");
void f_0825d524(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    if ((F(a0, 84, int) == 0))
        goto L2;
    FUN_0825d43c_v(a0, a0, a1, a2);
    FUN_0825d43c_v(a0, (a0 + 20), a1, a3);
    FUN_0825d43c_v(a0, (a0 + 40), a1, a4);
    FUN_0825d43c_v(a0, (a0 + 60), a1, a5);
    return;
L2:
    ;
}

void f_0826af14(void *a0, void *a1) __asm__("FUN_0826af14");
void f_0826af14(void *a0, void *a1)
{
    int t1, t2;
    t1 = F(a0, 212, int);
    if ((F(a0, 212, int) == 0)) {
        t2 = 0;
        goto L2;
    }
    t2 = (t1 + 8);
L2:
    if (!(F(a0, 8, int) == 0))
        goto L5;
    FUN_0826e684_v((a0 + 12), t2, a1);
    F(a0, 8, int) = (a0 + 12);
    if (!(t2 == 0))
        goto L5;
    FUN_08e832b0((int)d_09c90980, (int)s_09430ff4);
    return;
L5:
    ;
}

int f_0827c384(void *a0, void *a1, void *a2, void *a3, char a4) __asm__("FUN_0827c384");
int f_0827c384(void *a0, void *a1, void *a2, void *a3, char a4)
{
    if ((a0 == 0))
        goto L2;
    F(a0, 8, char) = a3;
    F(a0, 9, char) = a4;
    F(a0, 0, int) = a1;
    F(a0, 4, int) = a2;
    return FUN_0827c314(a0);
L2:
    return 8;
}

void f_08299ac8(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08299ac8");
void f_08299ac8(void *a0, void *a1, void *a2, void *a3)
{
    if ((F(a0, 12, int) == 1))
        goto L2;
    F(a0, 12, int) = 1;
    F(a0, 764, int) = a1;
    FUN_08e832b0((int)d_09cb7b34, (int)s_0945cad0, a1, a3);
    return;
L2:
    ;
}

int f_082a7ad0(void) __asm__("FUN_082a7ad0");
int f_082a7ad0(void)
{
    return FUN_082a7aac((~-(F((int)d_09cb8888, 0, int) > 4) + 3));
}

int f_082a7af8(void *a0, void *a1) __asm__("FUN_082a7af8");
int f_082a7af8(void *a0, void *a1)
{
    return FUN_082a7330((~-(F((int)d_09cb8888, 0, int) > 4) + 3), a0, a1);
}

void f_082bd56c(void *a0) __asm__("FUN_082bd56c");
void f_082bd56c(void *a0)
{
    int t1, t4;
    t1 = FUN_082bca26((a0 + 1768), 1);
    if ((t1 == 0))
        goto L2;
    FUN_082bd478_v((a0 + 8));
L2:
    t4 = FUN_082bca26((a0 + 1768), 4);
    if ((t4 == 0))
        goto L4;
    FUN_08e832b0_v((int)d_09a32f08, (int)s_09466c28, F(a0, 4, short), F(a0, 1764, int));
    return;
L4:
    ;
}
