/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fno-delayed-branch -fno-optimize-sibling-calls */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_097874e8[];
int FUN_089f99b8();
int FUN_08a21c40();
int FUN_08a36d3c();
int FUN_08a376a0();
int FUN_08a50470();
int FUN_08a68358();
int FUN_08a68550();
int FUN_08a6862c();
int FUN_08a68d70();
int FUN_08a69288();
int FUN_08a6c3e4();
int FUN_08a8bb5c();
int FUN_08b03e10();
int FUN_08b03e80();
int FUN_08b03ea8();
int FUN_08b03ec4();
int FUN_08b04a80();
int FUN_08b04ad4();
int FUN_08b04b38();
int FUN_08b04d18();
int FUN_08b27844();
int FUN_08b8f908();
int FUN_08b9d6dc();
int FUN_08b9d750();
int FUN_08b9e034();
void FUN_08a36d54_v() __asm__("FUN_08a36d54");
void FUN_08a374c4_v() __asm__("FUN_08a374c4");
void FUN_08a3766c_v() __asm__("FUN_08a3766c");
void FUN_08a6c5a8_v() __asm__("FUN_08a6c5a8");
void FUN_08b03e10_v() __asm__("FUN_08b03e10");

int f_08a02010(int a0, int a1) __asm__("FUN_08a02010");
int f_08a02010(int a0, int a1)
{
    int t1, t2, t4, t7;
    t1 = 2;
    if ((a1 == 1))
        goto L3;
    if ((a1 == 2))
        goto L4;
    goto L5;
L3:
    t1 = 3;
    goto L5;
L4:
    t1 = 4;
L5:
    t2 = FUN_08b03e80(a0);
    t4 = FUN_08b03e80(F(t2, 8, int));
    t7 = FUN_089f99b8(F(t4, 108, int), F(t2, 0, int), t1);
    FUN_08b03ea8(F(t2, 8, int));
    FUN_08b03ea8(a0);
    return t7;
}

int f_08a22080(int a0, int a1) __asm__("FUN_08a22080");
int f_08a22080(int a0, int a1)
{
    int t1, t4, t5, t7;
    t7 = 0;
    t1 = F(a1, 0, int);
    if ((F(a1, 0, int) == 1))
        goto L3;
    if ((t1 == 16))
        goto L4;
    goto L6;
L3:
    t5 = FUN_08a36d3c();
    F(a1, 4, int) = (F(t5, 4, int) & 1);
    FUN_08a36d54_v(a0);
    goto L5;
L4:
    t4 = FUN_08a21c40(a0, F(F(a1, 4, int), 20, int));
    F(a1, 8, int) = t4;
    F(a1, 12, int) = t4;
L5:
    t7 = 1;
L6:
    return t7;
}

int f_08a2c064(int a0, int a1) __asm__("FUN_08a2c064");
int f_08a2c064(int a0, int a1)
{
    int t1, t2, t3, t4, t5, t6, t8;
    t6 = 0;
    t8 = 0;
    t8 = 0;
    t1 = F(a1, 0, int);
    if ((F(a1, 0, int) == 8))
        goto L8;
    if ((t1 > 8))
        goto L4;
    if ((t1 == 7))
        goto L6;
    goto L12;
L4:
    if ((t1 == 23))
        goto L7;
    goto L12;
L6:
    t2 = FUN_08a36d3c();
    F(t2, 4, int) = F(a1, 4, int);
    F(t2, 8, int) = F(a1, 8, int);
    F(t2, 12, int) = F(a1, 12, int);
    FUN_08a36d54_v(a0);
    t8 = 1;
    goto L12;
L7:
    t8 = 1;
    t3 = FUN_08a36d3c();
    F(t3, 76, int) = F(a1, 4, int);
    F(t3, 80, int) = F(a1, 8, int);
    F(t3, 56, int) = F(a1, 12, int);
    F(t3, 68, int) = F(a1, 16, int);
    F(t3, 60, int) = F(a1, 20, int);
    F(t3, 72, int) = F(a1, 24, int);
    F(t3, 64, int) = F(a1, 28, int);
    FUN_08a36d54_v(a0);
    goto L11;
L8:
    t4 = FUN_08a376a0();
    t5 = F(a1, 4, int);
    if ((t4 == F(a1, 4, int)))
        goto L10;
    FUN_08a3766c_v(a0, t5);
    t6 = 1;
L10:
    t8 = 1;
    if ((t6 == 0))
        goto L12;
L11:
    FUN_08a374c4_v(a0);
L12:
    return t8;
}

int f_08a43464(int a0, int a1, int a2) __asm__("FUN_08a43464");
int f_08a43464(int a0, int a1, int a2)
{
    int t2, t4, t5, t7;
    if ((a1 == 0)) {
        t7 = 0;
        goto L11;
    }
    if ((a2 == 1))
        goto L7;
    if ((a2 > 1))
        goto L5;
    if ((a2 == 0)) {
        t2 = 2304;
        goto L10;
    }
    goto L9;
L5:
    if ((a2 == 2))
        goto L8;
    goto L9;
L7:
    t2 = 512;
    goto L10;
L8:
    t2 = 768;
    goto L10;
L9:
    t7 = 0;
    goto L11;
L10:
    t4 = FUN_08a50470(a1, 0, t2);
    t5 = (t4 == 0);
    t7 = t5;
L11:
    return t7;
}

int f_08a48df4(int a0, int a1, int a2) __asm__("FUN_08a48df4");
int f_08a48df4(int a0, int a1, int a2)
{
    int t1, t2, t3, t4, t6, t7;
    if ((a2 == 1))
        goto L7;
    if ((a2 > 1))
        goto L4;
    if ((a2 == 0))
        goto L6;
    goto L9;
L4:
    if ((a2 == 2))
        goto L8;
    goto L9;
L6:
    t1 = F(a0, 12, int);
    t4 = t1;
    goto L10;
L7:
    t3 = F(a0, 16, int);
    t4 = t3;
    goto L10;
L8:
    t2 = F(a0, 20, int);
    t4 = t2;
    goto L10;
L9:
    t4 = 0;
L10:
    t6 = FUN_08b04d18(F(a0, 4, int), t4);
    t7 = (t6 + F(F(a0, 4, int), 16, short));
    F((t6 + F(F(a0, 4, int), 16, short)), 0, int) = (F((t6 + F(F(a0, 4, int), 16, short)), 0, int) + a1);
    return t7;
}

int f_08a741f8(int a0, int a1) __asm__("FUN_08a741f8");
int f_08a741f8(int a0, int a1)
{
    int t2, t4, t6, t7, t10;
    if ((a1 == 1))
        goto L6;
    if ((a1 > 1))
        goto L4;
    if ((a1 == 0)) {
        t2 = 16;
        goto L9;
    }
    goto L8;
L4:
    if ((a1 == 2))
        goto L7;
    goto L8;
L6:
    t2 = 8;
    goto L9;
L7:
    t2 = 20;
    goto L9;
L8:
    t10 = 0;
    goto L11;
L9:
    t4 = FUN_08a6c3e4(F(a0, 4, int), t2);
    if ((t4 == 0)) {
        t10 = 0;
        goto L11;
    }
    t6 = FUN_08b04d18(F(a0, 4, int), t4);
    t7 = (t6 + F(F(a0, 4, int), 16, short));
    F((t6 + F(F(a0, 4, int), 16, short)), 0, int) = a0;
    F(t7, 4, int) = a1;
    FUN_08a6c5a8_v(F(a0, 4, int), F(a0, 20, int), 0, t4);
    t10 = t4;
L11:
    return t10;
}

int f_08aaa420(int a0, int a1, int a2, int a3) __asm__("FUN_08aaa420");
int f_08aaa420(int a0, int a1, int a2, int a3)
{
    int fr[12];
    int t1, t2, t4, t7, t14, t21, t22, t23;
    if (!(F(a2, 0, int) == 12)) {
        t23 = 0;
        goto L14;
    }
    F((int)fr, 0, int) = 2;
    t1 = F(a3, 16, int);
    F((int)fr, 4, int) = 0;
    F((int)fr, 8, int) = t1;
    t2 = F(a3, 4, int);
    F(a3, 16, int) = (t1 + 1);
    if (!(t2 == (int)d_097874e8))
        goto L4;
    if (!(F(F(a3, 12, int), 8, int) == t1))
        goto L9;
    goto L8;
L4:
    t4 = F(a2, 28, int);
    if ((F(a2, 28, int) == 0))
        goto L7;
    t7 = FUN_08b8f908(F(F(a3, 12, int), 4, int), t4);
    if (!(t7 == 0))
        goto L8;
    if (!(F(a2, 28, int) == 0))
        goto L9;
L7:
    t14 = FUN_08b8f908(F(F(a3, 12, int), 4, int), F(a2, 56, int));
    if ((t14 == 0))
        goto L9;
L8:
    F((int)fr, 4, int) = 1;
L9:
    if ((F(a3, 20, int) == 0))
        goto L11;
    F((int)fr, 4, int) = 0;
    goto L13;
L11:
    if ((F((int)fr, 4, int) == 0))
        goto L13;
    F(a3, 20, int) = 1;
L13:
    t21 = FUN_08a8bb5c(F(a3, 0, int), a0, (int)fr, 5);
    F(a3, 8, int) = t21;
    t22 = (t21 == 0);
    t23 = t22;
L14:
    return t23;
}

int f_08b01064(int a0, int a1, int a2) __asm__("FUN_08b01064");
int f_08b01064(int a0, int a1, int a2)
{
    int fr[8];
    int t1, t2, t12, t15;
    if ((a2 == 0)) {
        t15 = 0;
        goto L10;
    }
    F((int)fr, 0, int) = a0;
    F((int)fr, 4, int) = a1;
    F((int)fr, 16, int) = a2;
    t1 = FUN_08a69288(a2);
    F((int)fr, 20, int) = t1;
    if ((t1 == 0)) {
        t15 = 1;
        goto L10;
    }
    t2 = FUN_08a68358((int)fr, 46, 1);
    if ((t2 == 0)) {
        t15 = 0;
        goto L10;
    }
    goto L5;
L4:
    t15 = 1;
    goto L10;
L5:
    if (!(F((int)fr, 20, int) > 0))
        goto L9;
    FUN_08a6862c(((int)fr + 16), 16900, 3);
    if (!(F((int)fr, 20, int) > 0))
        goto L9;
    FUN_08a68550(((int)fr + 16), 16900, 3);
    t12 = FUN_08a68d70(F((int)fr, 8, int), F((int)fr, 12, int), F((int)fr, 24, int), F((int)fr, 28, int));
    if (!(t12 == 0))
        goto L4;
    goto L5;
L9:
    t15 = 0;
L10:
    return t15;
}

int f_08b2a964(int a0, int a1, int a2) __asm__("FUN_08b2a964");
int f_08b2a964(int a0, int a1, int a2)
{
    int t1, t3;
    F(a0, 68, int) = a1;
    if ((a1 == 0)) {
        t3 = 1;
        goto L9;
    }
    F(a0, 20, int) = 1;
    if (((unsigned short)a2 == 0))
        goto L4;
    if (((unsigned short)a2 == 1))
        goto L6;
    goto L7;
L4:
    t1 = FUN_08b27844(a0);
    if ((t1 == 0)) {
        t3 = 0;
        goto L9;
    }
    goto L8;
L6:
    F(a0, 64, int) = 0;
    goto L8;
L7:
    t3 = 0;
    goto L9;
L8:
    t3 = 1;
L9:
    return t3;
}

int f_08b9d7a0(int a0, int a1, int a2) __asm__("FUN_08b9d7a0");
int f_08b9d7a0(int a0, int a1, int a2)
{
    int t1, t2, t3, t4, t5, t6, t8, t9, t11;
    if (!(a1 > 0)) {
        t11 = 0;
        goto L13;
    }
    F(a0, 0, int) = a2;
    if ((a2 == 0))
        goto L4;
    if ((a2 == 1))
        goto L7;
    goto L11;
L4:
    t4 = FUN_08b04b38(a1);
    F(a0, 4, int) = t4;
    if ((t4 == 0)) {
        t11 = 0;
        goto L13;
    }
    t5 = FUN_08b9d6dc((a0 + 8), (a0 + 4), a1, a1);
    if (!(t5 == 0))
        goto L12;
    t6 = F(a0, 4, int);
    t8 = t6;
    t9 = FUN_08b03e10;
    goto L10;
L7:
    t1 = FUN_08b04a80(a1);
    F(a0, 4, int) = t1;
    if ((t1 == 0)) {
        t11 = 0;
        goto L13;
    }
    t2 = FUN_08b9d750((a0 + 8), t1, a1);
    if (!(t2 == 0))
        goto L12;
    t3 = F(a0, 4, int);
    t8 = t3;
    t9 = FUN_08b03ec4;
L10:
    ((void (*)())t9)(t8);
L11:
    t11 = 0;
    goto L13;
L12:
    t11 = 1;
L13:
    return t11;
}

int f_08b9e1e4(int a0, int a1, int a2) __asm__("FUN_08b9e1e4");
int f_08b9e1e4(int a0, int a1, int a2)
{
    int t1, t2, t3, t4, t5, t6;
    F(a2, 0, int) = 0;
    if ((a1 == 0))
        goto L3;
    if ((a1 == 1))
        goto L4;
    goto L5;
L3:
    t2 = F(a0, 0, int);
    t3 = t2;
    goto L6;
L4:
    t1 = F(a0, 4, int);
    t3 = t1;
    goto L6;
L5:
    t6 = -8;
    goto L10;
L6:
    t4 = FUN_08b04ad4(8);
    if ((t4 == 0)) {
        t6 = -6;
        goto L10;
    }
    t5 = FUN_08b9e034(t4, t3);
    if ((t5 == 0))
        goto L9;
    FUN_08b03e10_v(t4);
    t6 = t5;
    goto L10;
L9:
    F(a2, 0, int) = t4;
    t6 = 0;
L10:
    return t6;
}

int f_08a3de12(void *a0, void *a1) __asm__("FUN_08a3de12");
int f_08a3de12(void *a0, void *a1)
{
    int t1, t6, t10;
    t1 = F(a1, 4, int);
    if (!(F(a1, 4, int) >= 0))
        goto L7;
    if (!(t1 > 1))
        goto L4;
    if ((t1 == 2))
        goto L5;
    goto L7;
L4:
    t6 = (F(a0, 12, int) == F(a1, 36, int));
    t10 = t6;
    goto L8;
L5:
    if (!(F(a1, 24, int) >= F(a0, 4, int)))
        goto L7;
    if (!(F(a1, 28, int) > F(a0, 8, int))) {
        t10 = 1;
        goto L8;
    }
L7:
    t10 = 0;
L8:
    return t10;
}
