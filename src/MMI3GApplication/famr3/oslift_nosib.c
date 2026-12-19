/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09556290[];
extern char d_09cdf48c[];
extern char d_09cdfe90[];
extern char d_09ce053c[];
extern char d_09ce0578[];
extern char d_09ce0584[];
extern char d_09ce0840[];
extern char d_09ce0930[];
extern char d_09ce1444[];
extern char d_09ce1450[];
extern char d_09ce1690[];
extern char s_09548dd0[];
extern char s_09548de4[];
extern char s_095562d8[];
extern char s_0955e730[];
extern char s_0955e794[];
extern char s_0955e8f8[];
extern char s_09562800[];
extern char s_0956285c[];
extern char s_09564ec8[];
extern char s_095775c0[];
extern char s_09577610[];
extern char s_09577634[];
extern char s_095777fc[];
extern char s_09577884[];
extern char s_09577d2c[];
extern char s_0957b560[];
extern char s_0957b5bc[];
int FUN_0804c5e8();
int FUN_0805e9d8();
int FUN_080641d0();
int FUN_080796b0();
int FUN_0807d6b4();
int FUN_0807e738();
int FUN_080d3950();
int FUN_08176174();
int FUN_081761f8();
int FUN_0817628c();
int FUN_081766a8();
int FUN_08177218();
int FUN_085165c8();
int FUN_08516618();
int FUN_0851fc7c();
int FUN_0851fc90();
int FUN_0851fca4();
int FUN_0851ffbc();
int FUN_08551764();
int FUN_085a19c0();
int FUN_090721b4();
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079b9c_v() __asm__("FUN_08079b9c");
void FUN_08079c54_v() __asm__("FUN_08079c54");
void FUN_08079d18_v() __asm__("FUN_08079d18");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_08084800_v() __asm__("FUN_08084800");
void FUN_080ff20c_v() __asm__("FUN_080ff20c");
void FUN_08343ed8_v() __asm__("FUN_08343ed8");
void FUN_0854dbe0_v() __asm__("FUN_0854dbe0");
void FUN_08560768_v() __asm__("FUN_08560768");
void FUN_08560a14_v() __asm__("FUN_08560a14");
void FUN_08569b58_v() __asm__("FUN_08569b58");
void FUN_0856c428_v() __asm__("FUN_0856c428");
void FUN_0856c4cc_v() __asm__("FUN_0856c4cc");
void FUN_0856c608_v() __asm__("FUN_0856c608");
void FUN_0856c790_v() __asm__("FUN_0856c790");
void FUN_085753ac_v() __asm__("FUN_085753ac");
void FUN_08578dec_v() __asm__("FUN_08578dec");
void FUN_09028c98_v() __asm__("FUN_09028c98");

void f_08514ad0(void *a0, void *a1) __asm__("FUN_08514ad0");
void f_08514ad0(void *a0, void *a1)
{
    int fr[1];
    int t2, t3;
    FUN_08079758_v((int)fr, (int)d_09cdf48c);
    FUN_08079ddc_v((int)fr, (int)s_09548dd0, (F(a1, 0, int) + 17));
    t2 = FUN_085165c8();
    t3 = FUN_08516618(t2);
    if ((t3 == 2))
        goto L2;
    FUN_08079d18_v((int)fr, (int)s_09548de4);
L2:
    FUN_080641d0((a0 + 388), a1);
    F(a0, 392, int) = 1;
    ((void (*)())F(F(a0, 0, int), 48, int))(a0);
    FUN_0807970c_v((int)fr);
}

void f_08520340(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_08520340");
void f_08520340(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1, t2, t4, t5;
    t1 = FUN_0851ffbc(a0, (a0 + 40), a3);
    if ((t1 == 0))
        goto L2;
    t2 = FUN_0851fca4(t1);
    FUN_0807d6b4(a4, t2);
    t4 = FUN_0851fc7c(t1);
    F(a1, 0, short) = t4;
    t5 = FUN_0851fc90(t1);
    F(a2, 0, short) = t5;
L2:
    ;
}

void f_085203a4(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_085203a4");
void f_085203a4(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t1, t2, t4, t5;
    t1 = FUN_0851ffbc(a0, (a0 + 24), a3);
    if ((t1 == 0))
        goto L2;
    t2 = FUN_0851fca4(t1);
    FUN_0807d6b4(a4, t2);
    t4 = FUN_0851fc7c(t1);
    F(a1, 0, short) = t4;
    t5 = FUN_0851fc90(t1);
    F(a2, 0, short) = t5;
L2:
    ;
}

int f_08546bdc(void *a0, void *a1) __asm__("FUN_08546bdc");
int f_08546bdc(void *a0, void *a1)
{
    int t1;
    t1 = FUN_0807e738(600);
    if ((t1 == 0))
        goto L2;
    FUN_0854dbe0_v(t1, a1, F(a0, 272, int));
L2:
    return t1;
}

void f_08548078(void *a0) __asm__("FUN_08548078");
void f_08548078(void *a0)
{
    int fr[1];
    int t5, t7;
    FUN_08079758_v((int)fr, (int)d_09cdfe90);
    if ((F(a0, 616, int) == 0))
        goto L4;
    t5 = ((int (*)())F(F(F(a0, 312, int), 0, int), 12, int))(F(a0, 312, int), (a0 + 572), -1);
    if (!(t5 == 0))
        goto L3;
    FUN_08079d18_v((int)fr, (int)d_09556290, (unsigned char)F(a0, 568, char));
L3:
    t7 = FUN_08551764((a0 + 528));
    ((void (*)())F(F(t7, 0, int), 28, int))(t7, F(a0, 616, int));
    F(a0, 604, int) = 0;
    goto L5;
L4:
    FUN_08079c54_v((int)fr, (int)s_095562d8, (unsigned char)F(a0, 568, char));
L5:
    FUN_0807970c_v((int)fr);
}

void f_08561b08(void *a0) __asm__("FUN_08561b08");
void f_08561b08(void *a0)
{
    int fr[2];
    int t2;
    FUN_08079758_v((int)fr, (int)d_09ce0584);
    if (!(F(a0, 1908, int) == 5))
        goto L4;
    t2 = FUN_080796b0((int)fr, 64);
    if ((t2 == 0))
        goto L3;
    FUN_08079b9c_v((int)fr, (int)s_0955e730, F(a0, 1920, int));
L3:
    F((int)fr, 4, int) = 3;
    FUN_08560768_v((a0 + 656), F(a0, 1920, int), ((int)fr + 4), 1, 0);
    goto L5;
L4:
    FUN_0856c428_v((a0 + 756));
L5:
    FUN_0807970c_v((int)fr);
}

void f_08561ba8(void *a0) __asm__("FUN_08561ba8");
void f_08561ba8(void *a0)
{
    int fr[2];
    int t2;
    FUN_08079758_v((int)fr, (int)d_09ce0578);
    if (!(F(a0, 1908, int) == 5))
        goto L4;
    t2 = FUN_080796b0((int)fr, 64);
    if ((t2 == 0))
        goto L3;
    FUN_08079b9c_v((int)fr, (int)s_0955e794, -F(a0, 1920, int));
L3:
    F((int)fr, 4, int) = 3;
    FUN_08560768_v((a0 + 656), -F(a0, 1920, int), ((int)fr + 4), 0, 0);
    goto L5;
L4:
    FUN_0856c4cc_v((a0 + 756));
L5:
    FUN_0807970c_v((int)fr);
}

void f_08561d90(void *a0) __asm__("FUN_08561d90");
void f_08561d90(void *a0)
{
    int fr[1];
    FUN_08079758_v((int)fr, (int)d_09ce053c);
    FUN_08079ddc_v((int)fr, (int)s_0955e8f8);
    if (!(F(a0, 1908, int) == 8))
        goto L2;
    FUN_08560a14_v((a0 + 756));
L2:
    FUN_08569b58_v((a0 + 816));
    FUN_0807970c_v((int)fr);
}

void f_0856c838(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_0856c838");
void f_0856c838(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int fr[1];
    FUN_08079758_v((int)fr, (int)d_09ce0840);
    FUN_08079ddc_v((int)fr, (int)s_09562800, a1, a4);
    if (!(F(a0, 52, int) == 0))
        goto L4;
    FUN_08079ddc_v((int)fr, (int)s_0956285c);
    FUN_0856c790_v(a0, 0);
    if ((F(a0, 56, int) == 0))
        goto L3;
    FUN_0856c608_v(a0);
L3:
    F(a0, 52, int) = 1;
L4:
    FUN_0807970c_v((int)fr);
}

void f_085716ec(void *a0, void *a1) __asm__("FUN_085716ec");
void f_085716ec(void *a0, void *a1)
{
    int fr[1];
    int t1;
    FUN_08079758_v((int)fr, (int)d_09ce0930);
    t1 = FUN_080796b0((int)fr, 64);
    if ((t1 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_09564ec8, F(a1, 0, int));
L2:
    FUN_09028c98_v(0, 0, F(a0, 4492, int), F(a0, 4496, int), F(a0, 6048, char), (a0 + 6052), 0, 0);
    FUN_08177218(F(a0, 2324, int), (a0 + 1900), F(a1, 0, int));
    FUN_0807970c_v((int)fr);
}

void f_0859e8cc(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) __asm__("FUN_0859e8cc");
void f_0859e8cc(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6)
{
    int fr[1];
    int t1;
    FUN_08079758_v((int)fr, (int)d_09ce1450);
    t1 = FUN_080796b0((int)fr, 64);
    if ((t1 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_095775c0);
L2:
    FUN_081761f8(F(a0, 4, int), (F(a0, 12, int) + 1900), a1, a2, a3, F(a4, 0, int), F(a5, 0, int), F(a6, 0, int), 1);
    FUN_0807970c_v((int)fr);
}

void f_0859e9d0(void *a0, void *a1) __asm__("FUN_0859e9d0");
void f_0859e9d0(void *a0, void *a1)
{
    int fr[1];
    int t1;
    FUN_08079758_v((int)fr, (int)d_09ce1450);
    t1 = FUN_080796b0((int)fr, 64);
    if ((t1 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_09577610);
L2:
    FUN_08176174(F(a0, 4, int), (F(a0, 12, int) + 1900), a1, 1, 1);
    FUN_0807970c_v((int)fr);
}

void f_0859ea48(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_0859ea48");
void f_0859ea48(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int fr[1];
    int t1;
    FUN_08079758_v((int)fr, (int)d_09ce1450);
    t1 = FUN_080796b0((int)fr, 64);
    if ((t1 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_09577634);
L2:
    FUN_0817628c(F(a0, 4, int), (F(a0, 12, int) + 1900), a1, a2, F(a3, 0, int), F(a4, 0, int), F(a5, 0, int), 0);
    FUN_0807970c_v((int)fr);
}

void f_0859efc0(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_0859efc0");
void f_0859efc0(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int fr[1];
    int t1;
    FUN_08079758_v((int)fr, (int)d_09ce1444);
    t1 = FUN_080796b0((int)fr, 64);
    if ((t1 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_095777fc, F(a1, 0, int), F(a2, 0, int), F(a3, 0, int));
L2:
    ((void (*)())F((632 + F(F(a0, 12, int), 0, int)), 0, int))(F(a0, 12, int), (F(a0, 4, int) + 5384));
    FUN_08578dec_v(F(a0, 12, int), 0, F(a1, 0, int), F(a2, 0, int), F(a3, 0, int), F(a4, 0, int));
    FUN_0807970c_v((int)fr);
}

void f_0859f118(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_0859f118");
void f_0859f118(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int fr[1];
    int t1;
    FUN_08079758_v((int)fr, (int)d_09ce1444);
    t1 = FUN_080796b0((int)fr, 64);
    if ((t1 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_09577884, F(a1, 0, int), F(a2, 0, int), F(a3, 0, int), F(a4, 0, int));
L2:
    ((void (*)())F((632 + F(F(a0, 12, int), 0, int)), 0, int))(F(a0, 12, int), (F(a0, 4, int) + 4740));
    if ((F(a4, 0, int) == 0))
        goto L4;
    FUN_085753ac_v(F(a0, 12, int));
L4:
    FUN_08578dec_v(F(a0, 12, int), 1, F(a1, 0, int), F(a2, 0, int), F(a3, 0, int), 0);
    FUN_0807970c_v((int)fr);
}

void f_0859fd2c(void *a0, void *a1, void *a2) __asm__("FUN_0859fd2c");
void f_0859fd2c(void *a0, void *a1, void *a2)
{
    int fr[9];
    int t1;
    FUN_08079758_v((int)fr, (int)d_09ce1450);
    t1 = FUN_080796b0((int)fr, 64);
    if ((t1 == 0))
        goto L2;
    FUN_08079b9c_v((int)fr, (int)s_09577d2c);
L2:
    FUN_08343ed8_v(((int)fr + 4));
    FUN_081766a8(F(a0, 4, int), (F(a0, 12, int) + 1900), F(a1, 0, int), F(a2, 0, int), ((int)fr + 4), 1);
    FUN_080ff20c_v(((int)fr + 4));
    FUN_0807970c_v((int)fr);
}

int f_085a1984(void *a0, void *a1, void *a2) __asm__("FUN_085a1984");
int f_085a1984(void *a0, void *a1, void *a2)
{
    int t1, t4, t7;
    t1 = F(a0, 8, int);
    if (((!(F(a0, 8, int) == 0) & !(a1 == 0)) == 0)) {
        t7 = 0;
        goto L3;
    }
    if ((a2 == 0)) {
        t7 = 0;
        goto L3;
    }
    t4 = FUN_0804c5e8(a1, 1, a2, t1);
    F(a0, 16, int) = (F(a0, 16, int) + t4);
    t7 = t4;
L3:
    return t7;
}

int f_085a1a3c(void *a0) __asm__("FUN_085a1a3c");
int f_085a1a3c(void *a0)
{
    int fr[1];
    int t1, t2;
    t1 = FUN_085a19c0(a0);
    t2 = FUN_0805e9d8(a0, (int)fr);
    F(a0, 12, int) = 0;
    if ((F((int)fr, 0, int) == t1))
        goto L2;
    F(a0, 20, int) = 0;
L2:
    return t2;
}

void f_085ad82c(void *a0, void *a1, void *a2, void *a3) __asm__("FUN_085ad82c");
void f_085ad82c(void *a0, void *a1, void *a2, void *a3)
{
    int fr[1];
    int t4, t6;
    FUN_08079758_v((int)fr, (int)d_09ce1690);
    FUN_08079ddc_v((int)fr, (int)s_0957b5bc, F(a1, 0, int), F(a2, 0, int));
    if ((F(a3, 0, int) == 0))
        goto L2;
    t4 = FUN_080d3950(a3, 0);
    FUN_08079ddc_v((int)fr, (int)s_0957b560, F(t4, 0, int));
L2:
    F(a0, 1224, int) = 1;
    if (!(a0 == 0)) {
        t6 = (a0 + 728);
        goto L4;
    }
    t6 = 0;
L4:
    FUN_090721b4(F(a0, 1116, int), t6, F(a1, 0, int), F(a2, 0, int), a3, 1);
    FUN_0807970c_v((int)fr);
}

int f_085c9b5a(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_085c9b5a");
int f_085c9b5a(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t3;
    t3 = ((int (*)())F(F(a0, 0, int), 20, int))(a0, a1, a2, a3, a4);
    return t3;
}

int f_085c9b76(void *a0, void *a1, void *a2, void *a3, void *a4) __asm__("FUN_085c9b76");
int f_085c9b76(void *a0, void *a1, void *a2, void *a3, void *a4)
{
    int t3;
    t3 = ((int (*)())F(F(a0, 0, int), 20, int))(a0, a1, a2, a3, a4);
    return t3;
}

void f_085e67a0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7) __asm__("FUN_085e67a0");
void f_085e67a0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7)
{
    FUN_08084800_v(a0, 1, 0);
    F(a0, 32, char) = a1;
    F(a0, 33, char) = a2;
    F(a0, 36, int) = a3;
    F(a0, 40, int) = a4;
    F(a0, 44, int) = a5;
    F(a0, 48, int) = a6;
    F(a0, 52, int) = a7;
}
