/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09929998[];
extern char d_0992a78c[];
extern char d_0992a790[];
extern char d_0994a534[];
extern char d_0994a538[];
extern char d_099501b8[];
extern char d_09976a9c[];
extern char d_09978834[];
extern char d_099793a8[];
extern char d_0997951c[];
extern char d_09979594[];
extern char d_099856f0[];
extern char d_09a5b684[];
extern char d_09d11b3c[];
extern char d_09d6fc18[];
extern char d_09d6fc28[];
extern char d_09d77b38[];
extern char d_09d780ec[];
extern char d_09d78330[];
extern char d_09d7d3c8[];
extern char d_09d7d3d8[];
extern char d_09d7d418[];
extern char d_09d7d538[];
extern char s_09925ff4[];
extern char s_099286e4[];
extern char s_09928710[];
extern char s_0992873c[];
extern char s_09929580[];
extern char s_099295b8[];
extern char s_0992a794[];
extern char s_099320f4[];
extern char s_09932104[];
extern char s_0994a53c[];
extern char s_099501e4[];
int FUN_08048cd0();
int FUN_080498bc();
int FUN_08049910();
int FUN_08049e6c();
int FUN_0804a3c8();
int FUN_0804cc08();
int FUN_0804cd3c();
int FUN_080641d0();
int FUN_0806d7e8();
int FUN_0807193c();
int FUN_0808ab5c();
int FUN_0813706c();
int FUN_0827c2f0();
int FUN_0832a8b4();
int FUN_0874bde8();
int FUN_08e87ff0();
int FUN_08e880d8();
int FUN_08e881dc();
int FUN_08ea1dc4();
int FUN_08ea2890();
int FUN_08f3c9f8();
int FUN_08f43e94();
int FUN_08f4ad74();
int FUN_08f4adb4();
int FUN_08f4baee();
int FUN_08f5c9d8();
int FUN_08f712a0();
int FUN_08f7143c();
int FUN_08f71888();
int FUN_08f718f4();
int FUN_08f719c0();
int FUN_08f71c00();
int FUN_08f72f9c();
int FUN_08f735c8();
int FUN_08f77c10();
int FUN_08f9d414();
int FUN_08fd87d4();
int FUN_09037158();
int FUN_091441b8();
int FUN_0914b1ce();
void FUN_080641d0_v() __asm__("FUN_080641d0");
void FUN_08077774_v() __asm__("FUN_08077774");
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_0808fc4c_v() __asm__("FUN_0808fc4c");
void FUN_0809b69c_v() __asm__("FUN_0809b69c");
void FUN_0809ca50_v() __asm__("FUN_0809ca50");
void FUN_0809e178_v() __asm__("FUN_0809e178");
void FUN_0809e5c4_v() __asm__("FUN_0809e5c4");
void FUN_083158cc_v() __asm__("FUN_083158cc");
void FUN_083159a0_v() __asm__("FUN_083159a0");
void FUN_084f4cc0_v() __asm__("FUN_084f4cc0");
void FUN_08e832b0_v() __asm__("FUN_08e832b0");
void FUN_08e8ba78_v() __asm__("FUN_08e8ba78");
void FUN_08ea2ac8_v() __asm__("FUN_08ea2ac8");
void FUN_08f3ab7c_v() __asm__("FUN_08f3ab7c");
void FUN_08f3c9d8_v() __asm__("FUN_08f3c9d8");
void FUN_08f5c218_v() __asm__("FUN_08f5c218");
void FUN_08f71b80_v() __asm__("FUN_08f71b80");
void FUN_08f71e8c_v() __asm__("FUN_08f71e8c");
void FUN_08f71ea8_v() __asm__("FUN_08f71ea8");
void FUN_08f71ec0_v() __asm__("FUN_08f71ec0");
void FUN_08f9e844_v() __asm__("FUN_08f9e844");
void FUN_08fda55c_v() __asm__("FUN_08fda55c");
void FUN_09003240_v() __asm__("FUN_09003240");
void FUN_090034fc_v() __asm__("FUN_090034fc");
void FUN_09003794_v() __asm__("FUN_09003794");
void FUN_09003b54_v() __asm__("FUN_09003b54");
void FUN_0904d130_v() __asm__("FUN_0904d130");
void FUN_0904d52c_v() __asm__("FUN_0904d52c");
void FUN_0904d830_v() __asm__("FUN_0904d830");
void FUN_0904db3c_v() __asm__("FUN_0904db3c");
void FUN_0904ddd0_v() __asm__("FUN_0904ddd0");
void FUN_0904e110_v() __asm__("FUN_0904e110");
void FUN_09144184_v() __asm__("FUN_09144184");
void FUN_093a513c_v() __asm__("FUN_093a513c");

int f_08f3dd44(int a0, int a1, int a2, int a3, int a4) __asm__("FUN_08f3dd44");
int f_08f3dd44(int a0, int a1, int a2, int a3, int a4)
{
    int t1;
    if ((a3 == 0))
        goto L3;
    t1 = FUN_0804cc08((int)s_09925ff4);
    if ((t1 >= (a4 - 1)))
        goto L3;
    FUN_08048cd0(a3, (int)s_09925ff4);
L3:
    return 0;
}

int f_08f41f58(void *a0) __asm__("FUN_08f41f58");
int f_08f41f58(void *a0)
{
    int t2, t3, t4;
    if ((F(a0, 496, int) == 0)) {
        t4 = 0;
        goto L2;
    }
    t2 = FUN_0827c2f0((a0 + 56));
    t3 = (t2 == 0);
    t4 = t3;
L2:
    return t4;
}

void f_08f42cc4(void *a0, void *a1) __asm__("FUN_08f42cc4");
void f_08f42cc4(void *a0, void *a1)
{
    int fr[1];
    int t2;
    F((int)fr, 0, int) = F(a1, 66, short);
    t2 = FUN_08ea1dc4(4);
    FUN_08ea2890(t2, (int)fr, 4);
    if ((F(a0, 568, int) == 0))
        goto L2;
    FUN_08e832b0_v((int)d_09d6fc18, (int)s_099286e4, F((int)fr, 0, int));
L2:
    ;
}

void f_08f42d1c(void *a0, void *a1) __asm__("FUN_08f42d1c");
void f_08f42d1c(void *a0, void *a1)
{
    int fr[1];
    int t2;
    F((int)fr, 0, int) = F(a1, 60, int);
    t2 = FUN_08ea1dc4(3);
    FUN_08ea2890(t2, (int)fr, 4);
    if ((F(a0, 568, int) == 0))
        goto L2;
    FUN_08e832b0_v((int)d_09d6fc18, (int)s_09928710, F((int)fr, 0, int));
L2:
    ;
}

int f_08f42d70(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08f42d70");
int f_08f42d70(void *a0, void *a1, void *a2, void *a3)
{
    int fr[1];
    int t9, t10;
    FUN_08e832b0_v((int)d_09d6fc28, (int)s_0992873c, a2, a3);
    FUN_08f3ab7c_v((int)fr);
    FUN_08f3c9d8_v((int)fr);
    t9 = 0;
    goto L2;
L1:
    FUN_08ea2ac8_v(t9);
    FUN_08e880d8(100);
    t9 = (t9 + 1);
L2:
    t10 = FUN_08f3c9f8((int)fr, 10000);
    if ((t10 == 0))
        goto L1;
    return t10;
}

int f_08f43ea8(void *a0, int a1) __asm__("FUN_08f43ea8");
int f_08f43ea8(void *a0, int a1)
{
    int t1, t4;
    t4 = 0;
    t4 = 0;
    t1 = FUN_08f43e94(a0, a1);
    if ((t1 == 0)) {
        t4 = 0;
        goto L4;
    }
    if (!(F(((a1 << 4) + a0), 12, short) >= 0))
        goto L4;
    if (!(F(((a1 << 4) + a0), 20, int) == 0))
        goto L4;
    t4 = 1;
L4:
    return t4;
}

int f_08f43f28(int a0, int a1, int a2) __asm__("FUN_08f43f28");
int f_08f43f28(int a0, int a1, int a2)
{
    int t1;
    t1 = FUN_08f43e94(a0, a1);
    if ((t1 == 0))
        goto L2;
    F(((a1 << 4) + a0), 20, int) = a2;
L2:
    return t1;
}

int f_08f43f5c(int a0, int a1, int a2) __asm__("FUN_08f43f5c");
int f_08f43f5c(int a0, int a1, int a2)
{
    int t1;
    t1 = FUN_08f43e94(a0, a1);
    if ((t1 == 0))
        goto L2;
    F(((a1 << 4) + a0), 16, int) = a2;
L2:
    return t1;
}

int f_08f43f90(int a0, int a1) __asm__("FUN_08f43f90");
int f_08f43f90(int a0, int a1)
{
    int t1, t2, t4;
    t1 = FUN_08f43e94(a0, a1);
    if ((t1 == 0)) {
        t4 = -1;
        goto L2;
    }
    t2 = F(((a1 << 4) + a0), 16, int);
    t4 = t2;
L2:
    return t4;
}

int f_08f43fc0(int a0, int a1, int a2) __asm__("FUN_08f43fc0");
int f_08f43fc0(int a0, int a1, int a2)
{
    int t1;
    t1 = FUN_08f43e94(a0, a1);
    if ((t1 == 0))
        goto L2;
    F(((a1 << 4) + a0), 12, short) = a2;
L2:
    return t1;
}

int f_08f43ff8(int a0, int a1, int a2) __asm__("FUN_08f43ff8");
int f_08f43ff8(int a0, int a1, int a2)
{
    int t1;
    t1 = FUN_08f43e94(a0, a1);
    if ((t1 == 0))
        goto L2;
    F(((a1 << 4) + a0), 24, int) = a2;
L2:
    return t1;
}

int f_08f4402c(int a0, int a1) __asm__("FUN_08f4402c");
int f_08f4402c(int a0, int a1)
{
    int t1, t2, t4;
    t1 = FUN_08f43e94(a0, a1);
    if ((t1 == 0)) {
        t4 = 2147483647;
        goto L2;
    }
    t2 = F(((a1 << 4) + a0), 24, int);
    t4 = t2;
L2:
    return t4;
}

int f_08f46770(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08f46770");
int f_08f46770(void *a0, void *a1, void *a2, void *a3)
{
    int t1;
    FUN_08e832b0_v((int)d_09d6fc28, (int)s_09929580, a2, a3);
    F(a0, 4, int) = F(a1, 773824, int);
    t1 = FUN_08049910((a0 + 8), (a1 + 773828), 256);
    F(a0, 264, int) = F(a1, 774084, int);
    F(a0, 268, int) = F(a1, 774088, int);
    F(a0, 272, int) = F(a1, 774092, int);
    F(a0, 276, int) = F(a1, 774096, int);
    return t1;
}

int f_08f467e0(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08f467e0");
int f_08f467e0(void *a0, void *a1, void *a2, void *a3)
{
    int t1;
    FUN_08e832b0_v((int)d_09d6fc28, (int)s_099295b8, a2, a3);
    F(a1, 773824, int) = F(a0, 4, int);
    t1 = FUN_08049910((a1 + 773828), (a0 + 8), 256);
    F(a1, 774084, int) = F(a0, 264, int);
    F(a1, 774088, int) = F(a0, 268, int);
    F(a1, 774092, int) = F(a0, 272, int);
    F(a1, 774096, int) = F(a0, 276, int);
    return t1;
}

int f_08f47efc(void *a0, int a1) __asm__("FUN_08f47efc");
int f_08f47efc(void *a0, int a1)
{
    int t1, t4;
    if (!(a0 == 0))
        goto L2;
    FUN_08e8ba78_v(a0, (int)d_09929998, 104);
    t4 = -1;
    goto L5;
L2:
    if (!(a1 >= 0)) {
        t4 = -1;
        goto L5;
    }
    t1 = F(a0, 3906, short);
    if ((F(a0, 3906, short) > 15)) {
        t4 = -1;
        goto L5;
    }
    F((a0 + (t1 * 244)), 0, short) = a1;
    F(a0, 3906, short) = (F(a0, 3906, short) + 1);
    t4 = 0;
L5:
    return t4;
}

void f_08f4bb14(void *a0, void *a1) __asm__("FUN_08f4bb14");
void f_08f4bb14(void *a0, void *a1)
{
    int t1;
    F(a0, 0, int) = a1;
    F(a0, 4, int) = (int)d_0992a78c;
    F(a0, 8, int) = (int)d_0992a78c;
    t1 = F(a1, 8, int);
    if ((F(a1, 8, int) == 0))
        goto L2;
    ((void (*)())t1)();
L2:
    ;
}

void f_08f4bb4c(void *a0, void *a1) __asm__("FUN_08f4bb4c");
void f_08f4bb4c(void *a0, void *a1)
{
    int t1;
    F(a0, 0, int) = a1;
    t1 = F(a1, 16, int);
    if ((F(a1, 16, int) == 0))
        goto L2;
    ((void (*)())t1)();
L2:
    ;
}

void f_08f4bb68(void *a0) __asm__("FUN_08f4bb68");
void f_08f4bb68(void *a0)
{
    int t2, t3, t4, t5, t6;
    if ((a0 == 0))
        goto L6;
    FUN_08e881dc(2, a0);
    t2 = FUN_08f4baee(a0);
    t3 = FUN_08f4adb4(a0);
    t4 = FUN_08f4ad74(a0);
    if (!(t4 == 0)) {
        t5 = t4;
        goto L3;
    }
    t5 = (int)d_0992a790;
L3:
    FUN_08e832b0_v((int)d_09a5b684, (int)s_0992a794, t5, t2);
    if ((t3 == 0))
        goto L5;
    t6 = FUN_08e87ff0();
    ((void (*)())t3)(-1, t6);
L5:
    ((void (*)())t2)();
L6:
    ;
}

int f_08f4bc44(int a0) __asm__("FUN_08f4bc44");
int f_08f4bc44(int a0)
{
    int t1;
    t1 = FUN_08049e6c((int)d_09d11b3c, a0);
    return !((t1 & a0) == 0);
}

int f_08f5ca54(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_08f5ca54");
int f_08f5ca54(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int fr[1];
    int t1;
    F(a0, 180, int) = -1;
    FUN_083159a0_v((int)fr);
    FUN_08f5c218_v(a0, (int)fr, a2, 0, a3, a4, 0, -1, -1);
    t1 = FUN_08f5c9d8(a0, a1, (int)fr, a5);
    FUN_083158cc_v((int)fr);
    return t1;
}

int f_08f77a34(void *a0, void *a1, void *a2) __asm__("FUN_08f77a34");
int f_08f77a34(void *a0, void *a1, void *a2)
{
    if ((F(a0, 4, int) == 0))
        goto L2;
    FUN_0832a8b4(a1, (a0 + 8));
    F(a2, 0, char) = F(a0, 16, char);
L2:
    return F(a0, 4, int);
}

int f_08f785cc(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08f785cc");
int f_08f785cc(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t4;
    t4 = ((int (*)())F(F(F(a0, 316, int), 0, int), 188, int))(F(a0, 316, int), a1, a2, a3, a4);
    return t4;
}

int f_08f78610(void *a0, void *a1, void *a2) __asm__("FUN_08f78610");
int f_08f78610(void *a0, void *a1, void *a2)
{
    int t6, t11;
    t11 = 0;
    if (((!(a2 == 0) & !(a1 == 0)) == 0))
        goto L3;
    if ((F(a0, 364, int) == 0))
        goto L3;
    F(a0, 369, char) = F(a2, 0, char);
    FUN_08049910((a0 + 370), (a2 + 1), (a1 - 1), a1);
    t6 = ((unsigned char)F(a0, 369, char) + 1);
    t11 = t6;
    goto L4;
L3:
    F(a0, 369, char) = 0;
L4:
    return t11;
}

int f_08f791ac(void *a0, void *a1, void *a2) __asm__("FUN_08f791ac");
int f_08f791ac(void *a0, void *a1, void *a2)
{
    int t2, t4;
    t4 = 0;
    if (!(F(a0, 8, int) == 3))
        goto L2;
    t2 = FUN_08f77c10(a1, a2, (a0 + 4));
    t4 = t2;
L2:
    return t4;
}

int f_08f7bf68(void *a0, void *a1) __asm__("FUN_08f7bf68");
int f_08f7bf68(void *a0, void *a1)
{
    if ((a1 == a0))
        goto L2;
    FUN_080641d0_v(a0, a1);
    FUN_080641d0_v((a0 + 4), (a1 + 4));
    FUN_080641d0_v((a0 + 8), (a1 + 8));
    F(a0, 12, int) = F(a1, 12, int);
    F(a0, 16, int) = F(a1, 16, int);
L2:
    return a0;
}

int f_08f9d554(void *a0) __asm__("FUN_08f9d554");
int f_08f9d554(void *a0)
{
    if (!(F(a0, 36, int) == 0))
        goto L2;
    FUN_08f9d414(a0);
L2:
    return !(F(a0, 36, int) == 0);
}

int f_08fa1704(void *a0) __asm__("FUN_08fa1704");
int f_08fa1704(void *a0)
{
    int fr[1];
    int t3, t6, t8;
    FUN_08079758_v((int)fr, (int)d_09d77b38);
    if (((unsigned)(F(a0, 216, int) - 3) > (unsigned)1)) {
        t8 = 0;
        goto L6;
    }
    if ((F(a0, 220, int) == 0)) {
        t3 = (int)d_0994a534;
        goto L3;
    }
    t3 = (int)d_0994a538;
L3:
    FUN_08079ddc_v((int)fr, (int)s_0994a53c, t3, F(a0, 220, int));
    if ((F(a0, 220, int) == 0)) {
        t6 = (int)d_0994a534;
        goto L5;
    }
    t6 = (int)d_0994a538;
L5:
    FUN_08f9e844_v((int)s_0994a53c, t6, F(a0, 220, int));
    t8 = 1;
L6:
    FUN_0807970c_v((int)fr);
    return t8;
}

void f_08fab1a8(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08fab1a8");
void f_08fab1a8(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int fr[1];
    FUN_093a513c_v(a0, a1);
    F(a0, 8, int) = a2;
    F(a0, 0, int) = (int)d_099501b8;
    F(a0, 12, int) = a3;
    F(a0, 16, int) = a4;
    F(a0, 20, int) = 0;
    F(a0, 24, char) = 0;
    FUN_08079758_v((int)fr, (int)d_09d780ec);
    FUN_08079ddc_v((int)fr, (int)s_099501e4);
    FUN_0807970c_v((int)fr);
}

int f_08fbc8ac(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_08fbc8ac");
int f_08fbc8ac(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int fr[1];
    int t2;
    FUN_08079758_v((int)fr, (int)d_09d78330);
    if ((F(a0, 24, int) == 0))
        goto L3;
    t2 = F(a0, 32, int);
    if ((F(a0, 32, int) == 0))
        goto L3;
    ((int (*)())F(F(t2, 0, int), 380, int))(t2, 0, 0, 2, a5);
L3:
    FUN_0807970c_v((int)fr);
    return 1;
}

int f_08fd89c0(void *a0, void *a1, void *a2, void *a3, short a4, void *a5, void *a6) __asm__("FUN_08fd89c0");
int f_08fd89c0(void *a0, void *a1, void *a2, void *a3, short a4, void *a5, void *a6)
{
    int t1, t3, t6;
    if ((a6 == 0))
        goto L2;
    t1 = FUN_08fd87d4(a0, a2, a3, a4, a1, a6, 1);
    if ((t1 == 0)) {
        t6 = 0;
        goto L5;
    }
L2:
    t3 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L4;
    ((void (*)())F(F(t3, 0, int), 8, int))(t3, a1, a2, a3, a4, a5, -2);
L4:
    t6 = 1;
L5:
    return t6;
}

int f_08fd8be0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_08fd8be0");
int f_08fd8be0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int t1, t2, t5;
    if ((a5 == 0))
        goto L2;
    t1 = FUN_08fd87d4(a0, a1, a2, a3, 8, a5, 1);
    if (!(t1 == 0)) {
        t5 = 0;
        goto L5;
    }
L2:
    t2 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L4;
    ((void (*)())F(F(t2, 0, int), 8, int))(t2, 8, a1, a2, (short)a3, a4, -2);
L4:
    t5 = 1;
L5:
    return t5;
}

int f_08fd8ce8(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_08fd8ce8");
int f_08fd8ce8(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int t1, t2, t5;
    t1 = FUN_08fd87d4(a0, a1, a2, a3, 6, a5, 0);
    if ((t1 == 0)) {
        t5 = 0;
        goto L4;
    }
    t2 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L3;
    ((void (*)())F(F(t2, 0, int), 8, int))(t2, 6, a1, a2, (short)a3, a4, -2);
L3:
    t5 = 1;
L4:
    return t5;
}

int f_08fd8d68(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_08fd8d68");
int f_08fd8d68(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int t1, t2, t5;
    t1 = FUN_08fd87d4(a0, a1, a2, a3, 5, a5, 1);
    if ((t1 == 0)) {
        t5 = 0;
        goto L4;
    }
    t2 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L3;
    ((void (*)())F(F(t2, 0, int), 8, int))(t2, 5, a1, a2, (short)a3, a4, -2);
L3:
    t5 = 1;
L4:
    return t5;
}

int f_08fd8f44(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) __asm__("FUN_08fd8f44");
int f_08fd8f44(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6)
{
    int t1, t2, t7;
    t1 = FUN_08fd87d4(a0, a1, a2, a3, 10, a5, 1);
    if ((t1 == 0)) {
        t7 = 0;
        goto L4;
    }
    t2 = F(a0, 0, int);
    if (((!(F(a0, 0, int) == 0) & (a6 == 0)) == 0))
        goto L3;
    ((void (*)())F(F(t2, 0, int), 8, int))(t2, 10, a1, a2, (short)a3, a4, -2);
L3:
    t7 = 1;
L4:
    return t7;
}

int f_08fd8fd0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) __asm__("FUN_08fd8fd0");
int f_08fd8fd0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6)
{
    int t1, t2;
    t1 = FUN_08fd87d4(a0, a1, a2, a3, 2, a6, 0);
    if ((t1 == 0))
        goto L3;
    t2 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L3;
    ((void (*)())F(F(t2, 0, int), 8, int))(t2, 2, a1, a2, (short)a3, a4, a5);
L3:
    return 1;
}

int f_08fd9050(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) __asm__("FUN_08fd9050");
int f_08fd9050(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6)
{
    int t1, t2, t5;
    if ((a5 == 0))
        goto L2;
    t1 = FUN_08fd87d4(a0, a1, a2, a3, 1, a5, 1);
    if ((t1 == 0)) {
        t5 = 0;
        goto L5;
    }
L2:
    t2 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L4;
    ((void (*)())F(F(t2, 0, int), 8, int))(t2, 1, a1, a2, (short)a3, a4, a6);
L4:
    t5 = 1;
L5:
    return t5;
}

int f_08fda578(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08fda578");
int f_08fda578(void *a0, void *a1, void *a2, void *a3)
{
    int fr[3];
    int t3;
    if (((!(a1 == 0) & !(a2 == 0)) == 0)) {
        t3 = 0;
        goto L2;
    }
    F((int)fr, 4, int) = a1;
    F((int)fr, 0, int) = a2;
    F((int)fr, 8, int) = a3;
    FUN_08fda55c_v(a0, (int)fr);
    t3 = 1;
L2:
    return t3;
}

void f_09003ba8(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_09003ba8");
void f_09003ba8(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    FUN_0808fc4c_v(a0, a1, a2, a3, a4, a5);
    F(a0, 0, int) = (int)d_09976a9c;
    FUN_09003240_v((a0 + 184));
    FUN_090034fc_v((a0 + 560));
    FUN_09003794_v((a0 + 940));
    FUN_09003b54_v(a0, a1, a5);
}

void f_0900e614(void *a0) __asm__("FUN_0900e614");
void f_0900e614(void *a0)
{
    FUN_084f4cc0_v(a0);
    F(a0, 0, int) = (int)d_09978834;
    FUN_0809ca50_v((a0 + 252), 0, (int)d_09d7d538);
    F(a0, 4, int) = 1;
    F(a0, 192, int) = 1;
    F(a0, 8, int) = 0;
    F(a0, 200, int) = 1;
    F(a0, 12, int) = 1;
    F(a0, 196, int) = 0;
    F(a0, 204, int) = 0;
    F(a0, 16, short) = 514;
    F(a0, 224, int) = 1;
    F(a0, 20, int) = 36866;
    FUN_0809e178_v((a0 + 140), (a0 + 252));
    FUN_0809b69c_v((a0 + 180), 1, 0);
}

void f_09010930(void *a0) __asm__("FUN_09010930");
void f_09010930(void *a0)
{
    FUN_084f4cc0_v(a0);
    F(a0, 0, int) = (int)d_099793a8;
    FUN_0809ca50_v((a0 + 252), 0, (int)d_09d7d418);
    F(a0, 4, int) = 1;
    F(a0, 192, int) = 1;
    F(a0, 8, int) = 0;
    F(a0, 200, int) = 1;
    F(a0, 12, int) = 1;
    F(a0, 196, int) = 0;
    F(a0, 204, int) = 0;
    F(a0, 16, short) = 1059;
    F(a0, 224, int) = 1;
    F(a0, 20, int) = 36866;
    FUN_0809e178_v((a0 + 140), (a0 + 252));
    FUN_0809b69c_v((a0 + 180), 1, 0);
}

void f_09010d60(void *a0) __asm__("FUN_09010d60");
void f_09010d60(void *a0)
{
    FUN_084f4cc0_v(a0);
    F(a0, 0, int) = (int)d_0997951c;
    FUN_0809ca50_v((a0 + 252), 0, (int)d_09d7d3d8);
    F(a0, 4, int) = 1;
    F(a0, 192, int) = 1;
    F(a0, 8, int) = 0;
    F(a0, 200, int) = 1;
    F(a0, 12, int) = 1;
    F(a0, 196, int) = 0;
    F(a0, 204, int) = 0;
    F(a0, 16, short) = 1062;
    F(a0, 224, int) = 1;
    F(a0, 20, int) = 36866;
    FUN_0809e178_v((a0 + 140), (a0 + 252));
    FUN_0809b69c_v((a0 + 180), 1, 0);
}

void f_09010ef4(void *a0) __asm__("FUN_09010ef4");
void f_09010ef4(void *a0)
{
    FUN_084f4cc0_v(a0);
    F(a0, 0, int) = (int)d_09979594;
    FUN_0809ca50_v((a0 + 252), 0, (int)d_09d7d3c8);
    F(a0, 4, int) = 1;
    F(a0, 192, int) = 1;
    F(a0, 8, int) = 0;
    F(a0, 200, int) = 1;
    F(a0, 12, int) = 1;
    F(a0, 196, int) = 0;
    F(a0, 204, int) = 0;
    F(a0, 16, short) = 1063;
    F(a0, 224, int) = 1;
    F(a0, 20, int) = 36866;
    FUN_0809e178_v((a0 + 140), (a0 + 252));
    FUN_0809b69c_v((a0 + 180), 1, 0);
}

int f_0901617c(void *a0) __asm__("FUN_0901617c");
int f_0901617c(void *a0)
{
    ((void (*)())F(F(a0, 0, int), 44, int))();
    FUN_0809e5c4_v((a0 + 332));
    FUN_0809e5c4_v((a0 + 352));
    FUN_0809e5c4_v((a0 + 376));
    FUN_0809e5c4_v((a0 + 400));
    FUN_0809e5c4_v((a0 + 424));
    FUN_0809e5c4_v((a0 + 444));
    FUN_0809e5c4_v((a0 + 464));
    F(a0, 196, int) = 0;
    return 196;
}

int f_09019440(void *a0, int a1) __asm__("FUN_09019440");
int f_09019440(void *a0, int a1)
{
    int t2, t4, t5;
    t5 = 0;
    if ((a1 >= F(a0, 232, int)))
        goto L2;
    t2 = FUN_0807193c((a0 + 540), a1);
    t4 = (unsigned short)F(F(t2, 0, int), 20, short);
    t5 = t4;
L2:
    return t5;
}

int f_09028f58(void *a0, void *a1, int a2) __asm__("FUN_09028f58");
int f_09028f58(void *a0, void *a1, int a2)
{
    int t2, t3, t4, t9;
    t9 = 0;
    if ((F(a0, 0, int) == 0))
        goto L6;
    t2 = ((F(a0, 8, int) - F(a0, 4, int)) + 1);
    t3 = F(a0, 4, int);
    t4 = t2;
    if (!((unsigned)((F(a0, 8, int) - F(a0, 4, int)) + 1) > (unsigned)a2))
        goto L3;
    t4 = a2;
L3:
    if ((t4 == 0))
        goto L5;
    FUN_08049910(a1, t3, t4);
    F(a0, 4, int) = (F(a0, 4, int) + t4);
L5:
    t9 = t4;
L6:
    return t9;
}

int f_09037184(void *a0, void *a1) __asm__("FUN_09037184");
int f_09037184(void *a0, void *a1)
{
    int t1, t4, t5;
    t5 = 0;
    if ((a1 == 0))
        goto L3;
    t1 = FUN_09037158(a0, a1);
    t5 = 0;
    if ((t1 == 1))
        goto L3;
    t4 = ((int (*)())F(F(a1, 0, int), 20, int))(a1);
    t5 = (unsigned char)((unsigned)t4 >> 12);
L3:
    return t5;
}

int f_0903d30c(void *a0, void *a1) __asm__("FUN_0903d30c");
int f_0903d30c(void *a0, void *a1)
{
    int fr[1];
    int t1;
    F((int)fr, 0, char) = a1;
    t1 = FUN_0874bde8((a0 + 44), (int)fr);
    return !(t1 == -1);
}

void f_0904e17c(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_0904e17c");
void f_0904e17c(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    FUN_0808fc4c_v(a0, a1, a2, a3, a4, a5);
    F(a0, 0, int) = (int)d_099856f0;
    FUN_0904d130_v((a0 + 184));
    FUN_0904d52c_v((a0 + 700));
    FUN_0904d830_v((a0 + 1100));
    FUN_0904db3c_v((a0 + 1504));
    FUN_0904ddd0_v((a0 + 1884));
    FUN_0904e110_v(a0, a1, a5);
}