/* asmtree-cflags: -gcc=3.3 -Os -fno-strict-aliasing -fno-delayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_0977e484[];
extern char d_0977e4b3[];
extern char d_0978d764[];
extern char d_0978dd64[];
int FUN_08a338ec();
int FUN_08a36fe8();
int FUN_08a37230();
int FUN_08a6812a();
int FUN_08a68ad4();
int FUN_08a68df4();
int FUN_08a68e70();
int FUN_08a6aff4();
int FUN_08a6bef8();
int FUN_08a6cc14();
int FUN_08a95508();
int FUN_08af3f88();
int FUN_08b03e10();
int FUN_08b03e80();
int FUN_08b04b8c();
int FUN_08b04d18();
int FUN_08b08754();
int FUN_08b09140();
int FUN_08b0a2b0();
int FUN_08b0ac14();
int FUN_08b17bd4();
int FUN_08b19d08();
int FUN_08bd526c();
int FUN_08bd5f5c();
void FUN_08a43574_v() __asm__("FUN_08a43574");
void FUN_08a6b72c_v() __asm__("FUN_08a6b72c");
void FUN_08a6b7c8_v() __asm__("FUN_08a6b7c8");
void FUN_08af4184_v() __asm__("FUN_08af4184");
void FUN_08b03ea8_v() __asm__("FUN_08b03ea8");
void FUN_08b03f30_v() __asm__("FUN_08b03f30");
void FUN_08b51cdc_v() __asm__("FUN_08b51cdc");
void FUN_08b90e5c_v() __asm__("FUN_08b90e5c");
void FUN_08b912ec_v() __asm__("FUN_08b912ec");
void FUN_08b91340_v() __asm__("FUN_08b91340");
void FUN_08bd5e68_v() __asm__("FUN_08bd5e68");
void FUN_08c0090c_v() __asm__("FUN_08c0090c");

int f_08a33e4c(int a0, int a1, int a2, int a3) __asm__("FUN_08a33e4c");
int f_08a33e4c(int a0, int a1, int a2, int a3)
{
    int t1, t3, t4, t5, t6;
    t3 = 0;
    t4 = 0;
    t1 = FUN_08a36fe8();
    if (((F(a1, 24, int) & 1) == 0))
        goto L2;
    t4 = a3;
    goto L3;
L2:
    t3 = a3;
L3:
    t5 = FUN_08a37230(t1);
    t6 = FUN_08a338ec(t1);
    FUN_08a43574_v(t5, t6, t3, t4);
    return 1;
}

void f_08a46710(int a0) __asm__("FUN_08a46710");
void f_08a46710(int a0)
{
    int t3;
    if ((F(a0, 0, int) == -1))
        goto L4;
    if (!((F(a0, 8, int) & 1) == 0))
        goto L4;
    t3 = F(a0, 12, int);
    if ((F(a0, 12, int) == 0))
        goto L4;
    ((void (*)())t3)(a0);
L4:
    ;
}

int f_08a6b0d4(int a0, int a1) __asm__("FUN_08a6b0d4");
int f_08a6b0d4(int a0, int a1)
{
    int t1, t2, t3;
    t1 = FUN_08a6aff4(a0);
    t3 = -1;
    if ((t1 == 0))
        goto L2;
    F(t1, 0, int) = a1;
    t2 = (F(a0, 20, int) - 1);
    t3 = t2;
L2:
    return t3;
}

void f_08ab0d40(int a0, int a1) __asm__("FUN_08ab0d40");
void f_08ab0d40(int a0, int a1)
{
    int t1, t2, t3;
    t1 = F(a0, 32, int);
    t2 = (16384 | F(a0, 32, int));
    if (!(a1 == 0)) {
        t3 = t2;
        goto L2;
    }
    t3 = (-16385 & t1);
L2:
    F(a0, 32, int) = t3;
}

void f_08ab0d64(int a0, int a1) __asm__("FUN_08ab0d64");
void f_08ab0d64(int a0, int a1)
{
    int t1, t2, t3;
    t1 = F(a0, 32, int);
    t2 = (32768 | F(a0, 32, int));
    if (!(a1 == 0)) {
        t3 = t2;
        goto L2;
    }
    t3 = (-32769 & t1);
L2:
    F(a0, 32, int) = t3;
}

int f_08ad47fc(int a0, int a1, int a2) __asm__("FUN_08ad47fc");
int f_08ad47fc(int a0, int a1, int a2)
{
    int t5, t6, t9;
    t5 = FUN_08a6cc14(a0, F(a1, 0, int), F(a1, 4, int), F(a2, 0, int), F(a2, 4, int));
    if (!(t5 == 2)) {
        t9 = t5;
        goto L2;
    }
    t6 = (F(a1, 8, int) > F(a2, 8, int));
    t9 = t6;
L2:
    return t9;
}

int f_08af4570(int a0) __asm__("FUN_08af4570");
int f_08af4570(int a0)
{
    int fr[25];
    if ((F(a0, 8, int) >= 0))
        goto L2;
    FUN_08af4184_v(a0, (int)fr);
    FUN_08af3f88((int)fr, F(a0, 4, int), 0, 0, 0);
    F(a0, 8, int) = F((int)fr, 8, int);
L2:
    return F(a0, 8, int);
}

void f_08af6704(int a0) __asm__("FUN_08af6704");
void f_08af6704(int a0)
{
    if (((F(a0, 0, int) & 1) == 0))
        goto L2;
    FUN_08b03e10(F(a0, 16, int));
    return;
L2:
    ;
}

int f_08afe340(int a0, int a1, int a2) __asm__("FUN_08afe340");
int f_08afe340(int a0, int a1, int a2)
{
    int fr[4];
    int t1, t5, t8, t15, t19;
    t1 = FUN_08b03e80();
    if (!((F(t1, 0, int) & 1) == 0))
        goto L2;
    if ((F(t1, 8, int) == 0))
        goto L3;
L2:
    t19 = -1;
    goto L11;
L3:
    if (!(F(t1, 4, int) == 4))
        goto L9;
    F((int)fr, 0, int) = a1;
    F((int)fr, 4, int) = a2;
    t5 = FUN_08a68ad4((int)fr, 3);
    if ((t5 == 0)) {
        t19 = -1;
        goto L11;
    }
    if (!(F((int)fr, 12, int) > 1))
        goto L8;
    t8 = F((int)fr, 8, int);
    if (!(F(F((int)fr, 8, int), 0, char) == 45))
        goto L8;
    if ((F(t8, 1, char) == 45))
        goto L9;
L8:
    t19 = -8;
    goto L11;
L9:
    t15 = FUN_08b04b8c(F(t1, 16, int), a2);
    if ((t15 == 0)) {
        t19 = -6;
        goto L11;
    }
    FUN_08a6812a(F(F(t1, 16, int), 0, int), a1, a2);
    F(t1, 8, int) = a2;
    t19 = 0;
L11:
    FUN_08b03ea8_v(a0);
    return t19;
}

int f_08b09370(int a0) __asm__("FUN_08b09370");
int f_08b09370(int a0)
{
    int t1, t3, t4;
    t4 = 0;
    t1 = FUN_08b09140(a0);
    if (!(t1 >= 0)) {
        t4 = 0;
        goto L3;
    }
    if (!((F(a0, 8, int) & 1) == 0))
        goto L3;
    t3 = FUN_08b08754(a0, t1, 0);
    t4 = t3;
L3:
    return t4;
}

int f_08b0ceb8(int a0, int a1) __asm__("FUN_08b0ceb8");
int f_08b0ceb8(int a0, int a1)
{
    int t1, t2, t3, t4;
    t1 = FUN_08b04d18(a0, a1);
    t2 = (F(a0, 16, short) + t1);
    if (!((F((F(a0, 16, short) + t1), 0, int) & 1) == 0)) {
        t4 = 0;
        goto L2;
    }
    t3 = F(t2, 20, int);
    t4 = t3;
L2:
    return t4;
}

int f_08b108fc(int a0, int a1, int a2, int a3) __asm__("FUN_08b108fc");
int f_08b108fc(int a0, int a1, int a2, int a3)
{
    int fr[4];
    int t1, t3;
    t1 = FUN_08bd5f5c();
    if (!(F(t1, 0, int) == 21)) {
        t3 = 0;
        goto L3;
    }
    FUN_08bd5e68_v(a0, a1, (int)fr);
    if (!((F((int)fr, 0, int) & 1) == 0)) {
        t3 = 0;
        goto L3;
    }
    F(a2, 0, int) = F((int)fr, 4, int);
    F(a3, 0, int) = F((int)fr, 8, int);
    t3 = 1;
L3:
    return t3;
}

int f_08b33998(int a0, int a1, int a2, int a3) __asm__("FUN_08b33998");
int f_08b33998(int a0, int a1, int a2, int a3)
{
    int t1, t2, t3, t4;
    t1 = F(a0, 16, int);
    t2 = (((unsigned)F(F(a0, 16, int), 8, int) >> 8) & 1);
    if (!((((unsigned)F(F(a0, 16, int), 8, int) >> 8) & 1) == 0)) {
        t4 = -2;
        goto L3;
    }
    t3 = FUN_08b0ac14(t1, a1, a2, a3, t2);
    if (!(t3 == 0)) {
        t4 = t3;
        goto L3;
    }
    return FUN_08b0a2b0(t1, a2, a3);
L3:
    return t4;
}

int f_08b410d4(int a0, int a1, int a2, int a3) __asm__("FUN_08b410d4");
int f_08b410d4(int a0, int a1, int a2, int a3)
{
    int t2, t4, t6;
    if ((a0 == F(a3, 0, int))) {
        t6 = 0;
        goto L7;
    }
    t2 = FUN_08b19d08(a2, 0);
    if ((t2 == (int)d_0978dd64))
        goto L3;
    if (!(t2 == (int)d_0978d764))
        goto L4;
L3:
    t6 = 2;
    goto L7;
L4:
    if (!(t2 == ((int)d_0978dd64 + 120)))
        goto L6;
    t4 = FUN_08b17bd4(F(a3, 4, int), a0);
    if ((t4 == 0)) {
        t6 = 1;
        goto L7;
    }
L6:
    t6 = 0;
L7:
    return t6;
}

int f_08b53e08(int a0, int a1, int a2, int a3) __asm__("FUN_08b53e08");
int f_08b53e08(int a0, int a1, int a2, int a3)
{
    if (((((unsigned)((unsigned)F(F(a0, 12, int), 76, int) >> 8) >> 2) & 1) == 0))
        goto L2;
    FUN_08b912ec_v(a3, 30, 8, 137);
    FUN_08b91340_v(a3, 83, 12, 207, 100000);
    goto L3;
L2:
    FUN_08b51cdc_v(a0, a3);
L3:
    return 1;
}

int f_08b559e8(int a0, int a1, int a2, int a3) __asm__("FUN_08b559e8");
int f_08b559e8(int a0, int a1, int a2, int a3)
{
    int t2;
    t2 = FUN_08a95508((F(a0, 12, int) + 2976));
    if ((t2 == 0))
        goto L2;
    if (((((unsigned)F(F(a0, 12, int), 12, int) >> 16) & 1) == 0))
        goto L3;
L2:
    FUN_08b51cdc_v(a0, a3);
L3:
    return 1;
}

void f_08b91560(int a0) __asm__("FUN_08b91560");
void f_08b91560(int a0)
{
    int t1, t2, t7, t10;
    t1 = F(a0, 28, int);
    if ((F(a0, 28, int) == 0))
        goto L6;
    t2 = a0;
    t7 = t1;
L2:
    if ((F(t7, 1, char) == 0))
        goto L6;
    if (((F(((int)d_0977e4b3 + ((unsigned char)F(t7, 0, char) << 2)), 0, char) & 1) == 0))
        goto L5;
    FUN_08b90e5c_v(t2, t7);
L5:
    t10 = (t7 + F(((int)d_0977e484 + ((unsigned char)F(t7, 1, char) << 2)), 0, int));
    t7 = t10;
    goto L2;
L6:
    ;
}

int f_08ba9a48(int a0, int a1, int a2, int a3) __asm__("FUN_08ba9a48");
int f_08ba9a48(int a0, int a1, int a2, int a3)
{
    int t1, t2, t3, t4;
    t1 = F(a0, 16, int);
    t2 = (((unsigned)F(F(a0, 16, int), 8, int) >> 8) & 1);
    if (!((((unsigned)F(F(a0, 16, int), 8, int) >> 8) & 1) == 0)) {
        t4 = -2;
        goto L3;
    }
    t3 = FUN_08b0ac14(t1, a1, a2, a3, t2);
    if (!(t3 == 0)) {
        t4 = t3;
        goto L3;
    }
    return FUN_08b0a2b0(t1, a2, a3);
L3:
    return t4;
}

int f_08bd26b4(int a0, int a1) __asm__("FUN_08bd26b4");
int f_08bd26b4(int a0, int a1)
{
    F((F(a1, 16, int) + (F(a1, 12, int) + F(a1, 0, int))), 0, char) = 0;
    FUN_08b03f30_v();
    F(F(a0, 0, int), 4, int) = (F(a1, 12, int) + F(a1, 16, int));
    FUN_08b04b8c(a0, ((F(a1, 12, int) + F(a1, 16, int)) + 13));
    return (F(a1, 12, int) + F(a1, 16, int));
}

void f_08bd5294(int a0) __asm__("FUN_08bd5294");
void f_08bd5294(int a0)
{
    int t1, t2, t3, t4, t9, t10, t12;
    t1 = F(a0, 4, int);
    t2 = F(a0, 0, int);
    if ((F(a0, 4, int) == 0))
        goto L5;
    t3 = a0;
    t4 = t2;
    t9 = t1;
L2:
    t10 = FUN_08bd526c(t3, t9);
    FUN_08a6b72c_v(t4, t9);
    F(t4, 32, int) = (F(t4, 32, int) - 1);
    if (!(t10 == 0)) {
        t9 = t10;
        goto L2;
    }
    F(t3, 8, int) = t10;
    F(t3, 4, int) = t10;
    t12 = F(t4, 32, int);
    if (!(F(t4, 32, int) == 0))
        goto L5;
    F(t4, 28, int) = t12;
L5:
    ;
}

int f_08c00940(int a0) __asm__("FUN_08c00940");
int f_08c00940(int a0)
{
    int t2, t4, t6;
    t2 = (F(F(a0, 20, int), 36, int) & 1);
    if (!((F(F(a0, 20, int), 36, int) & 1) == 0)) {
        t6 = t2;
        goto L2;
    }
    FUN_08c0090c_v();
    t4 = (F(F(a0, 20, int), 36, int) | 1);
    F(F(a0, 20, int), 36, int) = (F(F(a0, 20, int), 36, int) | 1);
    t6 = t4;
L2:
    return t6;
}

int f_08c05cb4(int a0, int a1, int a2) __asm__("FUN_08c05cb4");
int f_08c05cb4(int a0, int a1, int a2)
{
    int t3, t5;
    t3 = FUN_08a68df4(F(a0, 1032, int), F(a0, 1036, int), a1, a2);
    if ((t3 == 0)) {
        t5 = 0;
        goto L2;
    }
    F(a0, 1032, int) = (F(a0, 1032, int) + a2);
    F(a0, 1036, int) = (F(a0, 1036, int) - a2);
    t5 = 1;
L2:
    return t5;
}

int f_08c05d00(int a0, int a1, int a2) __asm__("FUN_08c05d00");
int f_08c05d00(int a0, int a1, int a2)
{
    int t3, t5;
    t3 = FUN_08a68e70(F(a0, 1032, int), F(a0, 1036, int), a1, a2);
    if ((t3 == 0)) {
        t5 = 0;
        goto L2;
    }
    F(a0, 1032, int) = (F(a0, 1032, int) + a2);
    F(a0, 1036, int) = (F(a0, 1036, int) - a2);
    t5 = 1;
L2:
    return t5;
}

int f_08c4c2dc(int a0, int a1, int a2) __asm__("FUN_08c4c2dc");
int f_08c4c2dc(int a0, int a1, int a2)
{
    int t1, t2;
    t1 = FUN_08a6bef8((a0 + 180), a1);
    if ((t1 == 0)) {
        t2 = 0;
        goto L2;
    }
    FUN_08a6b7c8_v((a0 + 180), t1, a2);
    t2 = 1;
L2:
    return t2;
}

int f_08b298b0(int a0, int a1) __asm__("FUN_08b298b0");
int f_08b298b0(int a0, int a1)
{
    int t1;
    if (!(((F(a0, 28, int) ^ 1) & 1) == 0)) {
        t1 = 1;
        goto L4;
    }
    if ((a1 == 0))
        goto L3;
    if (!((((unsigned)F(a1, 8, int) >> 13) & 1) == 0)) {
        t1 = 1;
        goto L4;
    }
L3:
    t1 = 0;
L4:
    return t1;
}

int f_08a5a140(void *a0, void *a1, void *a2) __asm__("FUN_08a5a140");
int f_08a5a140(void *a0, void *a1, void *a2)
{
    int t1;
    if ((a1 == 0))
        goto L3;
    if (!(a2 == 0)) {
        t1 = 1128;
        goto L5;
    }
    t1 = 1120;
    goto L5;
L3:
    if (!(a2 == 0)) {
        t1 = 1124;
        goto L5;
    }
    t1 = 1116;
L5:
    return F((a0 + t1), 0, int);
}
