/* asmtree-cflags: -gcc=3.3 -Os -fno-strict-aliasing -fno-delayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
int FUN_08a3fb24();
int FUN_08a47a60();
int FUN_08a7bf30();
int FUN_08a7ec78();
int FUN_08a968e8();
int FUN_08acfce8();
int FUN_08acfd58();
int FUN_08acfda4();
int FUN_08acfe10();
int FUN_08acfe78();
int FUN_08acfee4();
int FUN_08acff58();
int FUN_08acffe4();
int FUN_08ad0330();
int FUN_08ad04a8();
int FUN_08ad0500();
int FUN_08ad0838();
int FUN_08ad08a0();
int FUN_08ad0aac();
int FUN_08ad0b94();
int FUN_08b0146e();
int FUN_08b014d0();
int FUN_08b03e80();
int FUN_08b09140();
int FUN_08b093b8();
int FUN_08b32e78();
int FUN_08b94208();
int FUN_08be1010();
int FUN_08be3878();
void FUN_08a6c5a8_v() __asm__("FUN_08a6c5a8");
void FUN_08a7bf7c_v() __asm__("FUN_08a7bf7c");
void FUN_08ab0d8c_v() __asm__("FUN_08ab0d8c");
void FUN_08b03ea8_v() __asm__("FUN_08b03ea8");

void f_08a1e608(void *a0) __asm__("FUN_08a1e608");
void f_08a1e608(void *a0)
{
    int t1;
    t1 = F(a0, 36, int);
    if ((F(a0, 36, int) == 0))
        goto L2;
    ((void (*)())t1)();
L2:
    ;
}

int f_08a3f39a(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_08a3f39a");
int f_08a3f39a(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int t4;
    t4 = ((int (*)())F(F(F(a0, 5936, int), 128, int), 36, int))(F(a0, 5944, int), a1, a2, a3, a4, a5);
    return t4;
}

int f_08a3f432(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08a3f432");
int f_08a3f432(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t4;
    t4 = ((int (*)())F(F(F(a0, 5936, int), 128, int), 52, int))(F(a0, 5944, int), a1, a2, a3, a4);
    return t4;
}

void f_08a3fb4a(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08a3fb4a");
void f_08a3fb4a(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    ((void (*)())F(F(F(a0, 5936, int), 128, int), 124, int))(F(a0, 5944, int), a1, a2, a3, a4);
}

int f_08a41074(void *a0, void *a1, int a2, void *a3) __asm__("FUN_08a41074");
int f_08a41074(void *a0, void *a1, int a2, void *a3)
{
    if ((((F(a3, 76792, int) >> a2) & 1) == 0))
        goto L2;
    return FUN_08a47a60(a3, (1 << a2), a1);
L2:
    return 1;
}

void f_08a723b0(void *a0) __asm__("FUN_08a723b0");
void f_08a723b0(void *a0)
{
    int t1;
    t1 = F(a0, 16, int);
    if ((F(a0, 16, int) == 0))
        goto L2;
    ((void (*)())t1)();
L2:
    ;
}

int f_08a723ca(void *a0) __asm__("FUN_08a723ca");
int f_08a723ca(void *a0)
{
    int t1, t2, t3;
    t1 = F(a0, 24, int);
    if ((F(a0, 24, int) == 0)) {
        t3 = 1;
        goto L2;
    }
    t2 = ((int (*)())t1)();
    t3 = t2;
L2:
    return t3;
}

int f_08a723e6(void *a0) __asm__("FUN_08a723e6");
int f_08a723e6(void *a0)
{
    int t1, t2, t3;
    t1 = F(a0, 28, int);
    if ((F(a0, 28, int) == 0)) {
        t3 = 1;
        goto L2;
    }
    t2 = ((int (*)())t1)();
    t3 = t2;
L2:
    return t3;
}

int f_08a7f374(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) __asm__("FUN_08a7f374");
int f_08a7f374(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6)
{
    int t1, t2, t5, t6, t9;
    t1 = FUN_08b03e80();
    F(t1, 4, int) = a1;
    t2 = FUN_08a7ec78(t1, a2, a3, a4, a5, a6);
    if (((t2 & 1) == 0))
        goto L3;
    if (!(F(F(a1, 0, int), 8, int) == 1))
        goto L3;
    t5 = FUN_08a7bf30(a1, 0);
    F(t5, 16, int) = (F(t5, 16, int) | 4);
    FUN_08a7bf7c_v(a1, 0);
L3:
    FUN_08b03ea8_v(a0);
    if (!(t2 == 0))
        goto L6;
    t6 = F(t1, 24, int);
    if ((F(t1, 24, int) > F(t1, 28, int)))
        goto L6;
    if (!(t6 >= F(t1, 20, int))) {
        t9 = 4;
        goto L7;
    }
L6:
    t9 = t2;
L7:
    return t9;
}

int f_08a93940(void *a0, void *a1) __asm__("FUN_08a93940");
int f_08a93940(void *a0, void *a1)
{
    int t1, t3, t7, t9;
    t1 = F(a0, 48, int);
    if ((F(a0, 48, int) == 0))
        goto L2;
    if (!((((unsigned)F(t1, 4, int) >> 14) & 1) == 0)) {
        t9 = 2147483647;
        goto L6;
    }
L2:
    t3 = FUN_08be1010(a1);
    if ((t3 == 0))
        goto L5;
    if ((F((196 + F(a1, 0, int)), 0, int) == 7))
        goto L5;
    t7 = FUN_08be3878(a1, F(F(a0, 0, int), 1404, int));
    if ((t7 == -2)) {
        t9 = 0;
        goto L6;
    }
L5:
    t9 = 2147483647;
L6:
    return t9;
}

int f_08a942a8(void *a0, void *a1) __asm__("FUN_08a942a8");
int f_08a942a8(void *a0, void *a1)
{
    int t1, t3, t5, t7;
    t1 = F(a0, 48, int);
    if ((F(a0, 48, int) == 0))
        goto L2;
    if (!((((unsigned)F(t1, 4, int) >> 14) & 1) == 0)) {
        t7 = 0;
        goto L6;
    }
L2:
    t5 = 0;
    t3 = FUN_08be1010(a1);
    if ((t3 == 0)) {
        t5 = 0;
        goto L5;
    }
    if ((F((196 + F(a1, 0, int)), 0, int) == 7))
        goto L5;
    t5 = 1;
L5:
    t7 = t5;
L6:
    return t7;
}

int f_08a99f68(void *a0, void *a1) __asm__("FUN_08a99f68");
int f_08a99f68(void *a0, void *a1)
{
    int fr[1];
    int t1, t2, t4, t5, t8;
    t1 = FUN_08a968e8(a0, a1, (int)fr);
    if ((t1 == 0))
        goto L4;
    t2 = F(F((int)fr, 0, int), 128, int);
    if ((F(F((int)fr, 0, int), 128, int) == 0))
        goto L4;
    t4 = F(t2, 0, int);
    if (!((((unsigned)F(F(t2, 0, int), 4, int) >> 20) & 1) == 0))
        goto L4;
    t5 = F(F(F(t4, 0, int), 0, int), 28, int);
    t8 = t5;
    goto L5;
L4:
    t8 = 0;
L5:
    return t8;
}

int f_08ab1d74(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08ab1d74");
int f_08ab1d74(void *a0, void *a1, void *a2, void *a3)
{
    int t1, t4;
    t1 = FUN_08acfce8(a0, a3);
    if ((t1 == 0)) {
        t4 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    F(a0, 32, int) = (F(a0, 32, int) | 65536);
    t4 = t1;
L4:
    return t4;
}

int f_08ab1de8(void *a0, void *a1, void *a2) __asm__("FUN_08ab1de8");
int f_08ab1de8(void *a0, void *a1, void *a2)
{
    int t1, t4;
    t1 = FUN_08acfd58(a0);
    if ((t1 == 0)) {
        t4 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    F(a0, 32, int) = (F(a0, 32, int) | 65536);
    t4 = t1;
L4:
    return t4;
}

int f_08ab1e5c(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08ab1e5c");
int f_08ab1e5c(void *a0, void *a1, void *a2, void *a3)
{
    int t1, t3;
    t1 = FUN_08acfda4(a0, a3);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab1ec4(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08ab1ec4");
int f_08ab1ec4(void *a0, void *a1, void *a2, void *a3)
{
    int t1, t3;
    t1 = FUN_08acfe10(a0, a3);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab1f2c(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08ab1f2c");
int f_08ab1f2c(void *a0, void *a1, void *a2, void *a3)
{
    int t1, t4;
    t1 = FUN_08acfe78(a0, a3);
    if ((t1 == 0)) {
        t4 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    F(a0, 32, int) = (F(a0, 32, int) | 65536);
    t4 = t1;
L4:
    return t4;
}

int f_08ab1fa0(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08ab1fa0");
int f_08ab1fa0(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1, t3;
    t1 = FUN_08acff58(a0, a3, a4);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab200c(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08ab200c");
int f_08ab200c(void *a0, void *a1, void *a2, void *a3)
{
    int t1, t3;
    t1 = FUN_08acfee4(a0, a3);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab2074(void *a0, void *a1, void *a2) __asm__("FUN_08ab2074");
int f_08ab2074(void *a0, void *a1, void *a2)
{
    int t1, t2, t4;
    t1 = FUN_08ad0b94(a0);
    if ((t1 == 0)) {
        t4 = 0;
        goto L5;
    }
    t2 = FUN_08acffe4(a0, t1);
    if ((t2 == 0)) {
        t4 = 0;
        goto L5;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L4;
    FUN_08ab0d8c_v(a0, a1);
L4:
    FUN_08a6c5a8_v(a0, a1, a2, t2);
    t4 = t2;
L5:
    return t4;
}

int f_08ab26d8(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08ab26d8");
int f_08ab26d8(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1, t3;
    t1 = FUN_08ad0838(a0, a3, a4);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab2744(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08ab2744");
int f_08ab2744(void *a0, void *a1, void *a2, void *a3)
{
    int t1, t3;
    t1 = FUN_08ad08a0(a0, a3);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab2840(void *a0, void *a1, void *a2) __asm__("FUN_08ab2840");
int f_08ab2840(void *a0, void *a1, void *a2)
{
    int t1, t3;
    t1 = FUN_08ad0aac(a0);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab28fc(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08ab28fc");
int f_08ab28fc(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1, t3;
    t1 = FUN_08ad0330(a0, a3, a4);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab2bbc(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_08ab2bbc");
int f_08ab2bbc(void *a0, void *a1, void *a2, void *a3)
{
    int t1, t3;
    t1 = FUN_08ad04a8(a0, a3);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08ab2c24(void *a0, void *a1, void *a2) __asm__("FUN_08ab2c24");
int f_08ab2c24(void *a0, void *a1, void *a2)
{
    int t1, t3;
    t1 = FUN_08ad0500(a0);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    if (((((unsigned)F(a0, 32, int) >> 11) & 1) == 0))
        goto L3;
    FUN_08ab0d8c_v(a0, a1);
L3:
    FUN_08a6c5a8_v(a0, a1, a2, t1);
    t3 = t1;
L4:
    return t3;
}

int f_08b01554(void *a0, int a1) __asm__("FUN_08b01554");
int f_08b01554(void *a0, int a1)
{
    int t1, t3, t4, t5, t6;
    t3 = a1;
    if (((((unsigned)a1 >> 8) & 1) == 0))
        goto L3;
    t1 = FUN_08b0146e(a0);
    t3 = a1;
    if ((t1 == 0))
        goto L3;
    t3 = (a1 & -257);
L3:
    t5 = (t3 & 128);
    t6 = t3;
    if (((t3 & 128) == 0))
        goto L6;
    t4 = FUN_08b014d0(a0);
    t5 = t4;
    t6 = t3;
    if ((t4 == 0))
        goto L6;
    t5 = t4;
    t6 = (t3 & -129);
L6:
    if ((t6 == 0))
        goto L8;
    return FUN_08a3fb24(F(a0, 568, int), t6, 1);
L8:
    return t5;
}

int f_08b05fa4(void *a0) __asm__("FUN_08b05fa4");
int f_08b05fa4(void *a0)
{
    int t1, t2, t3;
    t1 = F(a0, 4, int);
    if ((F(a0, 4, int) == 0)) {
        t3 = -8;
        goto L2;
    }
    t2 = ((int (*)())t1)();
    t3 = t2;
L2:
    return t3;
}

int f_08b09484(void *a0, void *a1, void *a2) __asm__("FUN_08b09484");
int f_08b09484(void *a0, void *a1, void *a2)
{
    int t1, t2, t3;
    if (((((unsigned)F(a0, 8, int) >> 15) & 1) == 0)) {
        t3 = -10;
        goto L4;
    }
    t1 = FUN_08b09140(a0);
    if ((t1 >= 0)) {
        t3 = 0;
        goto L4;
    }
    t2 = FUN_08b093b8(a0, a1, 0);
    if (!(t2 == 0)) {
        t3 = t2;
        goto L4;
    }
    F(a0, 2696, int) = a2;
    t3 = 0;
L4:
    return t3;
}

void f_08b33314(void *a0) __asm__("FUN_08b33314");
void f_08b33314(void *a0)
{
    if (((((unsigned)F(F(a0, 16, int), 8, int) >> 11) & 1) == 0))
        goto L2;
    FUN_08b32e78(a0, F(F(a0, 16, int), 1016, int));
    return;
L2:
    ;
}

int f_08b33cc8(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08b33cc8");
int f_08b33cc8(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1, t3;
    if ((F(a1, 0, char) == 35)) {
        t3 = 0;
        goto L5;
    }
    t1 = FUN_08b94208(a1, a2, 1);
    if ((t1 == 0)) {
        t3 = 0;
        goto L5;
    }
    if (!(a3 == 0))
        goto L4;
    if (((F(t1, 16, int) & 1) == 0)) {
        t3 = 0;
        goto L5;
    }
L4:
    F(a4, 0, int) = F(t1, 12, int);
    t3 = 1;
L5:
    return t3;
}
