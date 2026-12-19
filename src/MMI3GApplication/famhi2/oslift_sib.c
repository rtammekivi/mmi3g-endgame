/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_0968b434[];
extern char d_09727db8[];
extern char s_095cb47c[];
int FUN_08094a38();
int FUN_08094afc();
int FUN_08609c70();
int FUN_086a86b0();
int FUN_086b1640();
int FUN_08847b08();
int FUN_08892704();
int FUN_0889627c();
int FUN_089a36f8();
int FUN_089a3750();
int FUN_089eb8a4();
int FUN_08c5c738();
int FUN_08c65774();
int FUN_091e43c6();
int FUN_0920cd4a();
void FUN_08084cfc_v() __asm__("FUN_08084cfc");
void FUN_089ead44_v() __asm__("FUN_089ead44");
void FUN_089ed884_v() __asm__("FUN_089ed884");
void FUN_08f9ec3c_v() __asm__("FUN_08f9ec3c");

int f_086a8c60(void *a0) __asm__("FUN_086a8c60");
int f_086a8c60(void *a0)
{
    int t1, t2, t3;
    t1 = (a0 + 124);
    t2 = (a0 + 88);
    t3 = FUN_08609c70(t1);
    return FUN_086a86b0(a0, t2, (1 ^ t3));
}

int f_086d63a0(void *a0) __asm__("FUN_086d63a0");
int f_086d63a0(void *a0)
{
    if ((F(a0, 512, int) == 0))
        goto L4;
    if (!(F(a0, 476, int) == 0))
        goto L3;
    FUN_08084cfc_v(245, (int)s_095cb47c);
L3:
    FUN_08f9ec3c_v(F(a0, 476, int));
L4:
    return FUN_086b1640(a0);
}

int f_087dc6b8(void *a0, void *a1, void *a2) __asm__("FUN_087dc6b8");
int f_087dc6b8(void *a0, void *a1, void *a2)
{
    if (!(a1 == F(a0, 1180, int)))
        goto L2;
    if (((unsigned short)F(a0, 1184, short) == a2))
        goto L3;
L2:
    F(a0, 1180, int) = a1;
    F(a0, 1184, short) = a2;
    F(a0, 1205, char) = 0;
    return FUN_08094a38(F(a0, 1208, int));
L3:
    return 1184;
}

int f_08849ab8(void *a0, void *a1) __asm__("FUN_08849ab8");
int f_08849ab8(void *a0, void *a1)
{
    int t1, t2, t4, t8, t9;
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
    t4 = FUN_091e43c6(F(a0, 20, int));
    FUN_08847b08(t4, !(a1 == 0));
    t8 = FUN_091e43c6(F(a0, 20, int));
    return FUN_08c5c738(t8, 0, 5);
L3:
    return t9;
}

int f_08896394(void *a0) __asm__("FUN_08896394");
int f_08896394(void *a0)
{
    if ((F(a0, 1104, int) == 0))
        goto L2;
    return FUN_0889627c(a0, F((int)d_0968b434, 0, int), F((int)d_0968b434, 4, int));
L2:
    return FUN_08892704();
}

int f_089a46a4(void *a0, void *a1, void *a2) __asm__("FUN_089a46a4");
int f_089a46a4(void *a0, void *a1, void *a2)
{
    int t2;
    t2 = FUN_0920cd4a(F(a0, 428, int));
    FUN_089a36f8(t2, a1);
    FUN_089a3750(t2, a2);
    FUN_08c65774(t2, 2);
    F(a0, 480, int) = 1;
    return FUN_08094afc((a0 + 484), 1000, 1);
}

void f_089eda80(void *a0, void *a1, void *a2) __asm__("FUN_089eda80");
void f_089eda80(void *a0, void *a1, void *a2)
{
    F(a0, 0, int) = (int)d_09727db8;
    F(a0, 4, int) = 0;
    F(a0, 8, int) = 0;
    if (((!(a1 == 0) & !(a2 == 0)) == 0))
        goto L2;
    F(a0, 4, int) = a1;
    F(a0, 8, int) = a2;
    FUN_089ead44_v(a1);
    FUN_089ed884_v(F(a0, 8, int), F(a0, 4, int));
    FUN_089eb8a4(F(a0, 4, int));
    return;
L2:
    ;
}
