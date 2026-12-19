/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls -fomit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_093de588[];
extern char d_09827aa4[];
extern char d_0982bd38[];
extern char d_09a318d0[];
extern char d_09a318d4[];
extern char d_09a318e0[];
extern char d_09a5a6e4[];
extern char d_09d0b040[];
extern char s_08caa088[];
int FUN_08048cd0();
int FUN_08049814();
int FUN_08049910();
int FUN_0804a550();
int FUN_0806e984();
int FUN_0806e9b8();
int FUN_0806fcd8();
int FUN_0806fd0c();
int FUN_0807e738();
int FUN_080b611c();
int FUN_080b615c();
int FUN_080b7830();
int FUN_08c87d2c();
int FUN_08c8ac20();
int FUN_08c8af20();
int FUN_08c8b708();
int FUN_08c8b914();
int FUN_08c9024e();
int FUN_08ca2ae8();
int FUN_08caa79c();
int FUN_08caa7f4();
int FUN_08cc4c90();
int FUN_08ccb09c();
int FUN_08ccb6cc();
int FUN_08ccbe40();
int FUN_08ccc480();
int FUN_0924f574();
void FUN_0807e79c_v() __asm__("FUN_0807e79c");
void FUN_080b6064_v() __asm__("FUN_080b6064");
void FUN_080b6618_v() __asm__("FUN_080b6618");
void FUN_080b7d18_v() __asm__("FUN_080b7d18");
void FUN_08c89af8_v() __asm__("FUN_08c89af8");
void FUN_08c8a780_v() __asm__("FUN_08c8a780");
void FUN_08c8b154_v() __asm__("FUN_08c8b154");
void FUN_08cadd30_v() __asm__("FUN_08cadd30");
void FUN_08caddf4_v() __asm__("FUN_08caddf4");
void FUN_08cb8a48_v() __asm__("FUN_08cb8a48");
void FUN_08cc4298_v() __asm__("FUN_08cc4298");
void FUN_08cc734a_v() __asm__("FUN_08cc734a");
void FUN_08ccb340_v() __asm__("FUN_08ccb340");
void FUN_08ccea40_v() __asm__("FUN_08ccea40");
void FUN_08cdbb40_v() __asm__("FUN_08cdbb40");
void FUN_08cf4d8c_v() __asm__("FUN_08cf4d8c");
void FUN_09252288_v() __asm__("FUN_09252288");

int f_080b58ac(int a0) __asm__("FUN_080b58ac");
int f_080b58ac(int a0)
{
    int t1, t3, t4;
    F(a0, 0, int) = (int)d_093de588;
    t1 = F((int)d_09a318d0, 0, int);
    t4 = t1;
    if ((F((int)d_09a318d0, 0, int) == -1))
        goto L2;
    t3 = FUN_08049814(t1);
    t4 = t3;
L2:
    return t4;
}

int f_080b58d4(int a0) __asm__("FUN_080b58d4");
int f_080b58d4(int a0)
{
    int t1, t3, t4;
    F(a0, 0, int) = (int)d_093de588;
    t1 = F((int)d_09a318d0, 0, int);
    t4 = t1;
    if ((F((int)d_09a318d0, 0, int) == -1))
        goto L2;
    t3 = FUN_08049814(t1);
    t4 = t3;
L2:
    return t4;
}

int f_080b60e4(void) __asm__("FUN_080b60e4");
int f_080b60e4(void)
{
    int t2;
    if (!(F((int)d_09a318e0, 0, int) == 0))
        goto L4;
    t2 = FUN_0807e738(40);
    if ((t2 == 0))
        goto L3;
    FUN_080b6064_v(t2);
L3:
    F((int)d_09a318e0, 0, int) = t2;
L4:
    return F((int)d_09a318e0, 0, int);
}

void f_080b626c(int a0, int a1, int a2) __asm__("FUN_080b626c");
void f_080b626c(int a0, int a1, int a2)
{
    int t1;
    t1 = F(a0, 0, int);
    if (!(((F(a0, 0, int) == 0) | (a1 == 0)) == 0))
        goto L2;
    FUN_08049910(a1, t1);
    F(a0, 0, int) = (F(a0, 0, int) + a2);
    F(a0, 4, int) = (F(a0, 4, int) - a2);
L2:
    ;
}

int f_080b63b0(int a0) __asm__("FUN_080b63b0");
int f_080b63b0(int a0)
{
    int t1, t2, t4, t6, t7;
    t7 = 0;
    if ((a0 == 0))
        goto L6;
    t1 = FUN_0804a550(a0, 92);
    t4 = t1;
    if (!(t1 == 0))
        goto L4;
    t2 = FUN_0804a550(a0, 47);
    t6 = a0;
    if ((t2 == 0))
        goto L5;
    t4 = t2;
L4:
    t6 = (t4 + 1);
L5:
    t7 = t6;
L6:
    return t7;
}

int f_080b7314(int a0, int a1, int a2) __asm__("FUN_080b7314");
int f_080b7314(int a0, int a1, int a2)
{
    int t1;
    t1 = FUN_080b7830(a1, (a0 + a2), 1);
    if ((t1 == 0))
        goto L2;
    F(t1, 24, int) = a1;
    goto L3;
L2:
    FUN_080b7d18_v(a1, (a0 + a2));
L3:
    return t1;
}

int f_08c87acc(int a0, int a1) __asm__("FUN_08c87acc");
int f_08c87acc(int a0, int a1)
{
    int t1;
    t1 = FUN_0807e738(808);
    if ((t1 == 0))
        goto L2;
    FUN_08c8a780_v(t1, (a1 + 8), 514, F(a1, 0, int));
L2:
    return t1;
}

int f_08c87d54(int a0, int a1) __asm__("FUN_08c87d54");
int f_08c87d54(int a0, int a1)
{
    int t1, t5, t6;
    t1 = F(a0, 0, int);
    if (!(F(a0, 0, int) == F(a1, 0, int))) {
        t6 = 0;
        goto L3;
    }
    if ((t1 == 0)) {
        t6 = 1;
        goto L3;
    }
    t5 = FUN_08c87d2c(F(a0, 8, int), F(a1, 8, int), t1);
    t6 = t5;
L3:
    return t6;
}

int f_08c89bec(int a0, int a1) __asm__("FUN_08c89bec");
int f_08c89bec(int a0, int a1)
{
    int t1;
    t1 = FUN_0807e738(920);
    if ((t1 == 0))
        goto L2;
    FUN_08c89af8_v(t1, a0, a1);
L2:
    return t1;
}

int f_08c8ad60(int a0, int a1, int a2) __asm__("FUN_08c8ad60");
int f_08c8ad60(int a0, int a1, int a2)
{
    FUN_0806e9b8(a0, a1, a2);
    FUN_08c8ac20(a1, (a0 + 56));
    return a1;
}

int f_08c8b060(int a0, int a1) __asm__("FUN_08c8b060");
int f_08c8b060(int a0, int a1)
{
    FUN_0806e984();
    FUN_08c8af20(a1, (a0 + 56));
    return a1;
}

int f_08c8b184(int a0) __asm__("FUN_08c8b184");
int f_08c8b184(int a0)
{
    int t1;
    t1 = FUN_0807e738(808);
    if ((t1 == 0))
        goto L2;
    FUN_08c8b154_v(t1, a0);
L2:
    return t1;
}

int f_08c8b800(int a0, int a1, int a2) __asm__("FUN_08c8b800");
int f_08c8b800(int a0, int a1, int a2)
{
    FUN_0806fd0c(a0, a1, a2);
    FUN_08c8b708(a1, (a0 + 56));
    return a1;
}

int f_08c8ba0c(int a0, int a1) __asm__("FUN_08c8ba0c");
int f_08c8ba0c(int a0, int a1)
{
    FUN_0806fcd8();
    FUN_08c8b914(a1, (a0 + 56));
    return a1;
}

int f_08c9089c(int a0) __asm__("FUN_08c9089c");
int f_08c9089c(int a0)
{
    int t1, t2, t3;
    t1 = F(a0, 28, int);
    t3 = 0;
    if ((F(a0, 28, int) == 0))
        goto L3;
    t2 = FUN_08c9024e(t1);
    t3 = 0;
    if ((t2 == 0))
        goto L3;
    t3 = 1;
L3:
    return t3;
}

void f_08ca2b3c(int a0) __asm__("FUN_08ca2b3c");
void f_08ca2b3c(int a0)
{
    int t6, t8;
    if (!(F(a0, 196, int) == 0))
        goto L7;
    if (!(F(a0, 200, int) == 0))
        goto L7;
    if (!(F(a0, 56, int) == 0))
        goto L4;
    if ((F(a0, 60, int) == 0))
        goto L7;
L4:
    t6 = F(a0, 52, int);
    if ((F(a0, 52, int) == -1))
        goto L7;
    t8 = FUN_08ca2ae8(a0, t6);
    if ((t8 == 0))
        goto L7;
    F(a0, 200, int) = 1;
L7:
    ;
}

void f_08ca7e94(int a0) __asm__("FUN_08ca7e94");
void f_08ca7e94(int a0)
{
    if ((a0 == 0))
        goto L2;
    F(a0, 0, int) = 0;
    F(a0, 4, int) = 0;
    F(a0, 8, char) = 0;
    F(a0, 9, char) = 0;
    F(a0, 10, short) = 0;
L2:
    ;
}

int f_08ca7eae(int a0, int a1) __asm__("FUN_08ca7eae");
int f_08ca7eae(int a0, int a1)
{
    int t1, t3;
    if ((a0 == 0)) {
        t3 = 0;
        goto L3;
    }
    if ((a1 == 0)) {
        t3 = 0;
        goto L3;
    }
    t1 = (F(a0, 4, int) - F(a1, 4, int));
    t3 = t1;
L3:
    return t3;
}

int f_08caa838(int a0) __asm__("FUN_08caa838");
int f_08caa838(int a0)
{
    int t1, t2, t3, t4;
    t1 = ((int (*)())(int)s_08caa088)();
    F(a0, 44, int) = t1;
    t4 = t1;
    if ((t1 == 0))
        goto L3;
    t2 = FUN_08caa79c(a0, 0);
    t4 = t2;
    if (!(t2 == 0))
        goto L3;
    t3 = FUN_08caa7f4(a0);
    F(a0, 44, int) = t3;
    t4 = t3;
L3:
    return t4;
}

int f_08cab054(int a0) __asm__("FUN_08cab054");
int f_08cab054(int a0)
{
    return ((F((int)d_09a5a6e4, 0, int) - 1) * a0);
}

int f_08cae3f4(int a0, int a1, int a2, int a3) __asm__("FUN_08cae3f4");
int f_08cae3f4(int a0, int a1, int a2, int a3)
{
    int t2;
    F((1008 + ((F(a1, 0, int) * 20) + a0)), 0, int) = a2;
    t2 = ((F(a1, 0, int) * 20) + a0);
    F((1012 + ((F(a1, 0, int) * 20) + a0)), 0, int) = a3;
    return t2;
}

int f_08cb3368(int a0, int a1, int a2) __asm__("FUN_08cb3368");
int f_08cb3368(int a0, int a1, int a2)
{
    int t1;
    if (!(a0 >= a1)) {
        t1 = a1;
        goto L3;
    }
    if ((a0 > a2)) {
        t1 = a2;
        goto L3;
    }
    t1 = a0;
L3:
    return t1;
}

void f_08cb6528(int a0, int a1) __asm__("FUN_08cb6528");
void f_08cb6528(int a0, int a1)
{
    F((116136 + (((a1 & 7) + (a1 & 7)) + a0)), 0, short) = a1;
}

void f_08cb77c4(int a0) __asm__("FUN_08cb77c4");
void f_08cb77c4(int a0)
{
    int t1, t2;
    t1 = F(a0, 32, int);
    if ((F(a0, 32, int) == 0))
        goto L2;
    FUN_0807e79c_v(t1);
L2:
    t2 = F(a0, 44, int);
    F(a0, 32, int) = 0;
    if ((F(a0, 44, int) == 0))
        goto L4;
    FUN_0807e79c_v(t2);
L4:
    F(a0, 44, int) = 0;
    FUN_080b6618_v(a0);
}

int f_08cb8a6a(int a0, int a1) __asm__("FUN_08cb8a6a");
int f_08cb8a6a(int a0, int a1)
{
    int t1, t2;
    t2 = 0;
    t1 = F(a0, 36, int);
    if ((F(a0, 36, int) == 0))
        goto L2;
    if (!(t1 == a1))
        goto L3;
L2:
    t2 = 1;
L3:
    return t2;
}

int f_08cbf668(int a0) __asm__("FUN_08cbf668");
int f_08cbf668(int a0)
{
    int t1, t3;
    t1 = F(a0, 20, int);
    if (!(F(a0, 20, int) > 0)) {
        t3 = 0;
        goto L2;
    }
    F(a0, 32, int) = t1;
    F(a0, 24, int) = 0;
    F(a0, 28, int) = 0;
    FUN_08cadd30_v(a0);
    FUN_08caddf4_v(a0, 0, -1, 0);
    FUN_08cb8a48_v(a0, 0, (unsigned short)F(a0, 20, int));
    t3 = 1;
L2:
    return t3;
}

int f_08cc4604(int a0, int a1) __asm__("FUN_08cc4604");
int f_08cc4604(int a0, int a1)
{
    int t1;
    t1 = FUN_08cc4c90(a0);
    if ((t1 == 0))
        goto L2;
    FUN_08cc4298_v(t1, a1);
L2:
    return t1;
}

int f_08cc6224(int a0) __asm__("FUN_08cc6224");
int f_08cc6224(int a0)
{
    int t1, t2;
    if (((unsigned)a0 > (unsigned)15)) {
        t2 = 0;
        goto L2;
    }
    t1 = F(((int)d_09d0b040 + (a0 << 2)), 0, int);
    t2 = t1;
L2:
    return t2;
}

int f_08cc7328(int a0, int a1) __asm__("FUN_08cc7328");
int f_08cc7328(int a0, int a1)
{
    int t1, t3;
    t1 = (F(a0, 2372, int) + a1);
    if (!((F(a0, 2372, int) + a1) == (a0 + 2384))) {
        t3 = 0;
        goto L2;
    }
    F(a0, 2372, int) = t1;
    F(a0, 28, int) = 0;
    t3 = 1;
L2:
    return t3;
}

int f_08cc7354(int a0) __asm__("FUN_08cc7354");
int f_08cc7354(int a0)
{
    int t5;
    t5 = 0;
    if (!(F(a0, 0, int) == 0))
        goto L2;
    if ((F(a0, 4, int) == 0))
        goto L3;
L2:
    t5 = 1;
L3:
    return t5;
}

int f_08cc7368(int a0) __asm__("FUN_08cc7368");
int f_08cc7368(int a0)
{
    int t9;
    t9 = 0;
    if ((F(a0, 16, int) > F(a0, 8, int)))
        goto L2;
    if (!(F(a0, 20, int) > F(a0, 12, int)))
        goto L3;
L2:
    t9 = 1;
L3:
    return t9;
}

int f_08ccb454(int a0, int a1, int a2) __asm__("FUN_08ccb454");
int f_08ccb454(int a0, int a1, int a2)
{
    int t1, t2;
    if ((a1 == 0)) {
        t2 = 0;
        goto L3;
    }
    F(a1, 0, char) = 0;
    t1 = FUN_08ccb09c(a0);
    if ((t1 == 0)) {
        t2 = 0;
        goto L3;
    }
    FUN_08ccb340_v(a0, (a0 + 1272), a1, a2);
    t2 = 1;
L3:
    return t2;
}

int f_08ccb49c(int a0) __asm__("FUN_08ccb49c");
int f_08ccb49c(int a0)
{
    int t9;
    t9 = 0;
    if (!(F(a0, 0, int) == 0))
        goto L4;
    if (!(F(a0, 4, int) == 0))
        goto L4;
    if ((F(a0, 16, int) > F(a0, 8, int)))
        goto L4;
    if (!(F(a0, 20, int) > F(a0, 12, int)))
        goto L5;
L4:
    t9 = 1;
L5:
    return t9;
}

int f_08ccc444(int a0) __asm__("FUN_08ccc444");
int f_08ccc444(int a0)
{
    int t1, t2;
    t1 = FUN_08ccbe40(a0);
    if ((t1 == 0)) {
        t2 = 0;
        goto L2;
    }
    t2 = (t1 + 12);
L2:
    return t2;
}

int f_08ccc784(int a0, int a1, int a2, int a3) __asm__("FUN_08ccc784");
int f_08ccc784(int a0, int a1, int a2, int a3)
{
    int t1, t2, t3;
    t1 = FUN_08ccc480(a0, a1, a2);
    t3 = 0;
    if ((t1 == 0))
        goto L3;
    t2 = FUN_08ccb6cc(a0, a2, a3);
    t3 = 0;
    if ((t2 == 0))
        goto L3;
    t3 = 1;
L3:
    return t3;
}

int f_08cce034(int a0, int a1, int a2, int a3) __asm__("FUN_08cce034");
int f_08cce034(int a0, int a1, int a2, int a3)
{
    int t1, t2;
    FUN_08ccea40_v((a0 + 124), a3);
    F(a0, 120, int) = a2;
    t1 = a1;
    if (!(a1 == 0))
        goto L2;
    t1 = (int)d_09827aa4;
L2:
    t2 = FUN_08048cd0(a0, t1);
    return t2;
}

int f_08cd0580(int a0) __asm__("FUN_08cd0580");
int f_08cd0580(int a0)
{
    int t2;
    if (!((((unsigned)25 >= (unsigned)(unsigned short)(a0 - 97)) | ((unsigned)31 >= (unsigned)(unsigned short)(a0 - 224))) == 0)) {
        t2 = (unsigned short)(a0 - 32);
        goto L2;
    }
    t2 = a0;
L2:
    return t2;
}

int f_08cd1464(int a0, int a1, int a2) __asm__("FUN_08cd1464");
int f_08cd1464(int a0, int a1, int a2)
{
    int t6;
    t6 = 0;
    if (!(a1 >= F(a0, 8, int)))
        goto L5;
    t6 = 0;
    if ((a1 >= F(a0, 16, int)))
        goto L5;
    t6 = 0;
    if (!(a2 >= F(a0, 12, int)))
        goto L5;
    t6 = 0;
    if ((a2 >= F(a0, 20, int)))
        goto L5;
    t6 = 1;
L5:
    return t6;
}

int f_08cdbbd8(int a0, int a1, int a2, int a3) __asm__("FUN_08cdbbd8");
int f_08cdbbd8(int a0, int a1, int a2, int a3)
{
    int t2, t4, t8;
    if (!(a1 >= 0))
        goto L3;
    if ((a1 >= F(a0, 8, int)))
        goto L3;
    t2 = F(a0, 0, int);
    if (!(F(a0, 0, int) == 0))
        goto L4;
L3:
    FUN_08cc734a_v(a3);
    t8 = 0;
    goto L5;
L4:
    t4 = (a1 * 24);
    FUN_08cdbb40_v((t2 + (a1 * 24)), a2);
    FUN_08049910(a3, ((F(a0, 0, int) + t4) + 16), 6);
    t8 = a2;
L5:
    return t8;
}

int f_08ce1dc0(int a0) __asm__("FUN_08ce1dc0");
int f_08ce1dc0(int a0)
{
    int t1, t4, t5;
    t1 = F((int)d_09a318d4, 0, int);
    if ((F((int)d_09a318d4, 0, int) == 0)) {
        t5 = 0;
        goto L2;
    }
    t4 = ((int (*)())F(F(t1, 0, int), 20, int))(t1, a0);
    t5 = t4;
L2:
    return t5;
}

int f_08cf50c4(int a0, int a1) __asm__("FUN_08cf50c4");
int f_08cf50c4(int a0, int a1)
{
    int t1;
    t1 = FUN_08cc4c90(a0);
    if ((t1 == 0))
        goto L2;
    FUN_08cf4d8c_v(t1, a1);
L2:
    return t1;
}

int f_092463cc(int a0, int a1) __asm__("FUN_092463cc");
int f_092463cc(int a0, int a1)
{
    int t1, t3;
    if (((unsigned)a1 > (unsigned)15)) {
        t3 = 0;
        goto L2;
    }
    t1 = F(((a1 << 2) + a0), 32, int);
    t3 = t1;
L2:
    return t3;
}

int f_0924d6f4(int a0, int a1, int a2) __asm__("FUN_0924d6f4");
int f_0924d6f4(int a0, int a1, int a2)
{
    int t6;
    t6 = 0;
    if (!(a1 >= F(a0, 20, int)))
        goto L5;
    t6 = 0;
    if ((a1 >= F(a0, 28, int)))
        goto L5;
    t6 = 0;
    if (!(a2 >= F(a0, 24, int)))
        goto L5;
    t6 = 0;
    if ((a2 >= F(a0, 32, int)))
        goto L5;
    t6 = 1;
L5:
    return t6;
}

int f_0924d714(int a0, int a1, int a2) __asm__("FUN_0924d714");
int f_0924d714(int a0, int a1, int a2)
{
    int t7;
    t7 = 0;
    if (!(a1 > F(a0, 20, int)))
        goto L4;
    if ((a1 >= F(a0, 28, int)))
        goto L4;
    if (!(a2 > F(a0, 24, int)))
        goto L4;
    if (!(a2 >= F(a0, 32, int)))
        goto L5;
L4:
    t7 = 1;
L5:
    return t7;
}

int f_0924f5ac(int a0) __asm__("FUN_0924f5ac");
int f_0924f5ac(int a0)
{
    int t1, t2, t3;
    if (!(F(a0, 0, char) == 1)) {
        t3 = 0;
        goto L2;
    }
    t1 = FUN_0924f574(a0);
    t2 = ((unsigned)7 >= (unsigned)(t1 & 63));
    t3 = t2;
L2:
    return t3;
}

int f_09250484(int a0) __asm__("FUN_09250484");
int f_09250484(int a0)
{
    int t1, t2, t4;
    t1 = F(a0, 0, int);
    t2 = F(F(a0, 0, int), 0, char);
    t4 = 0;
    if ((F(F(a0, 0, int), 0, char) == 0))
        goto L3;
    t4 = 0;
    if (!(F(t1, 1, char) == -89))
        goto L3;
    F(a0, 0, int) = (t1 + 2);
    t4 = t2;
L3:
    return t4;
}

int f_092517a8(int a0, int a1, int a2) __asm__("FUN_092517a8");
int f_092517a8(int a0, int a1, int a2)
{
    int t1, t2;
    t1 = FUN_080b611c(a0);
    F(a1, 0, int) = t1;
    t2 = FUN_080b611c(a0);
    F(a2, 0, int) = t2;
    return t2;
}

int f_09251810(int a0, int a1, int a2) __asm__("FUN_09251810");
int f_09251810(int a0, int a1, int a2)
{
    int t1, t2;
    t1 = FUN_080b615c(a0);
    F(a1, 0, int) = t1;
    t2 = FUN_080b615c(a0);
    F(a2, 0, int) = t2;
    return t2;
}

int f_09252470(int a0) __asm__("FUN_09252470");
int f_09252470(int a0)
{
    if ((F(a0, 12, int) >= 0))
        goto L2;
    FUN_09252288_v(a0);
L2:
    return F(a0, 12, int);
}

int f_0925469c(int a0) __asm__("FUN_0925469c");
int f_0925469c(int a0)
{
    int t1;
    if ((a0 == 144))
        goto L2;
    if (!(a0 == 160)) {
        t1 = a0;
        goto L3;
    }
L2:
    t1 = 37;
L3:
    return t1;
}

int f_08cb3ae8(int a0) __asm__("FUN_08cb3ae8");
int f_08cb3ae8(int a0)
{
    return (~-(F(a0, 904, int) > 34) + 19);
}

int f_08cc1474(int a0, int a1) __asm__("FUN_08cc1474");
int f_08cc1474(int a0, int a1)
{
    if (!(a1 >= 0))
        goto L3;
    if ((a1 >= F(a0, 32, int)))
        goto L3;
    return (F(a0, 48, int) + (a1 << 4));
L3:
    return 0;
}

int f_08cd039e(int a0, int a1) __asm__("FUN_08cd039e");
int f_08cd039e(int a0, int a1)
{
    int t5;
    if ((a1 == 0)) {
        t5 = 0;
        goto L6;
    }
    if (((unsigned)a0 > (unsigned)127))
        goto L3;
    F(a1, 0, char) = a0;
    F(a1, 1, char) = 0;
    t5 = 1;
    goto L6;
L3:
    if (((unsigned)a0 > (unsigned)2047))
        goto L5;
    F(a1, 0, char) = (-64 | ((unsigned)a0 >> 6));
    F(a1, 1, char) = ((63 & a0) | -128);
    F(a1, 2, char) = 0;
    t5 = 2;
    goto L6;
L5:
    F(a1, 0, char) = (((unsigned)a0 >> 12) | -32);
    F(a1, 1, char) = ((((unsigned)a0 >> 6) & 63) | -128);
    F(a1, 2, char) = ((63 & a0) | -128);
    F(a1, 3, char) = 0;
    t5 = 3;
L6:
    return t5;
}

int f_08ccb4c0(void *a0) __asm__("FUN_08ccb4c0");
int f_08ccb4c0(void *a0)
{
    return F((10260 + ((F(a0, 20812, int) * 264) + a0)), 0, int);
}

int f_08ccb4d8(void *a0) __asm__("FUN_08ccb4d8");
int f_08ccb4d8(void *a0)
{
    return ((unsigned)2 >= (unsigned)(F((10264 + ((F(a0, 20812, int) * 264) + a0)), 0, int) - 4));
}

int f_08cce9ec(void *a0) __asm__("FUN_08cce9ec");
int f_08cce9ec(void *a0)
{
    int t1;
    t1 = F(a0, 1560, short);
    if ((~F(a0, 1560, short) >= 0))
        goto L2;
    return ((F(a0, 1072, int) + t1) + 1);
L2:
    return (F(a0, 1072, int) + 1);
}

int f_08cd2610(void *a0, int a1) __asm__("FUN_08cd2610");
int f_08cd2610(void *a0, int a1)
{
    if (!(a1 >= 0))
        goto L3;
    if ((((F(a0, 20816, int) > a1) & (39 >= a1)) == 0))
        goto L3;
    return (((a1 * 264) + a0) + 10252);
L3:
    return (a0 + 20548);
}

int f_080b72d0(int a0) __asm__("FUN_080b72d0");
int f_080b72d0(int a0)
{
    return !(F(a0, 14, char) == 0);
}

int f_08cc73d4(void *a0) __asm__("FUN_08cc73d4");
int f_08cc73d4(void *a0)
{
    return (F(a0, 0, int) - F((204 + a0), 0, int));
}

void f_08caebf8(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08caebf8");
void f_08caebf8(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    F(a1, 0, int) = F(a0, 0, int);
    F(a2, 0, int) = F(a0, 4, int);
    F(a3, 0, int) = F(a0, 8, int);
    F(a4, 0, int) = F(a0, 12, int);
}

void f_08cb3d14(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08cb3d14");
void f_08cb3d14(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    F(a0, 32, int) = a1;
    F(a0, 36, int) = a2;
    F(a0, 40, int) = a3;
    F(a0, 44, int) = a4;
}

void f_08cb75d0(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08cb75d0");
void f_08cb75d0(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    F(a0, 252, int) = a1;
    F(a0, 256, int) = a2;
    F(a0, 260, int) = a3;
    F(a0, 264, int) = a4;
}

void f_08cc2880(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08cc2880");
void f_08cc2880(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    F(a0, 0, int) = a1;
    F(a0, 12, int) = a4;
    F(a0, 24, int) = a4;
    F(a0, 4, int) = a2;
    F(a0, 8, int) = a3;
    F(a0, 20, int) = a3;
    F(a0, 36, int) = 0;
}

void f_08cf17f0(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08cf17f0");
void f_08cf17f0(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    F(a0, 4, int) = a1;
    F(a0, 0, int) = (int)d_0982bd38;
    F(a0, 8, int) = a2;
    F(a0, 12, int) = a3;
    F(a0, 16, int) = a4;
}
