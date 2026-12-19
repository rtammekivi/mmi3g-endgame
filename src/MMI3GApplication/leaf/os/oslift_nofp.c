/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fomit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_093de588[];
extern char d_09a318c4[];
extern char d_09a318c8[];
extern char d_09a318cc[];
extern char d_09a318d0[];
extern char d_09a5ae68[];
extern char d_09a5ae6c[];
extern char d_09a610f4[];
extern char d_09d0b3cc[];
int FUN_08049638();
int FUN_08049814();
int FUN_08049910();
int FUN_0804cc08();
int FUN_0806ebec();
int FUN_0807e414();
int FUN_0807e738();
int FUN_08093164();
int FUN_080b5744();
int FUN_080b6ef0();
int FUN_08c8970c();
int FUN_08c90944();
int FUN_08ca8004();
int FUN_08ccb6cc();
int FUN_08ccbe40();
int FUN_08ccc784();
int FUN_08cce368();
int FUN_08cdc4c8();
int FUN_0925043c();
void FUN_080b570c_v() __asm__("FUN_080b570c");
void FUN_08c8a780_v() __asm__("FUN_08c8a780");

int f_080b5410(int a0) __asm__("FUN_080b5410");
int f_080b5410(int a0)
{
    return FUN_08049638((a0 * 1000));
}

int f_080b5434(void) __asm__("FUN_080b5434");
int f_080b5434(void)
{
    int t1;
    FUN_080b570c_v((int)d_09a318c8);
    t1 = F((int)d_09a318c4, 0, int);
    if (!(F((int)d_09a318c4, 0, int) == 0))
        goto L2;
    F((int)d_09a318cc, 0, int) = ((unsigned short)F(F((int)d_09a610f4, 0, int), 32, short) + F((int)d_09a610f4, 0, int));
L2:
    F((int)d_09a318c4, 0, int) = (t1 + 1);
    return FUN_080b5744((int)d_09a318c8);
}

int f_080b58fc(int a0) __asm__("FUN_080b58fc");
int f_080b58fc(int a0)
{
    int t1;
    F(a0, 0, int) = (int)d_093de588;
    t1 = F((int)d_09a318d0, 0, int);
    if ((F((int)d_09a318d0, 0, int) == -1))
        goto L2;
    FUN_08049814(t1);
L2:
    return FUN_0807e414(a0);
}

int f_08c87790(int a0, int a1) __asm__("FUN_08c87790");
int f_08c87790(int a0, int a1)
{
    int t1;
    t1 = FUN_0807e738(808);
    if ((t1 == 0))
        goto L2;
    FUN_08c8a780_v(t1, (a1 + 8), 517, F(a1, 0, int));
L2:
    F(t1, 40, int) = F(a1, 4, int);
    return FUN_0806ebec(a0, t1);
}

int f_08c89800(int a0, int a1) __asm__("FUN_08c89800");
int f_08c89800(int a0, int a1)
{
    int t1;
    t1 = FUN_08c8970c(a0, 5);
    FUN_08049910((t1 + 112), a1, 20);
    return FUN_08093164(a0, t1);
}

void f_08c944d0(int a0, int a1) __asm__("FUN_08c944d0");
void f_08c944d0(int a0, int a1)
{
    F(a0, 460, int) = a1;
    if ((a1 == 0))
        goto L2;
    FUN_08c90944(a1);
    return;
L2:
    ;
}

int f_08ca8118(int a0, int a1) __asm__("FUN_08ca8118");
int f_08ca8118(int a0, int a1)
{
    if ((a0 == 0))
        goto L3;
    if ((a1 == 0))
        goto L3;
    return FUN_08ca8004(F(a0, 0, int), (unsigned short)F(a0, 10, short), F(a1, 0, int), (unsigned short)F(a1, 10, short));
L3:
    return 0;
}

void f_08cc48a0(int a0, int a1) __asm__("FUN_08cc48a0");
void f_08cc48a0(int a0, int a1)
{
    F(a0, 0, int) = a1;
    if ((a1 == 0))
        goto L2;
    FUN_080b6ef0(a1);
    return;
L2:
    ;
}

int f_08ccc7c4(int a0, int a1, int a2) __asm__("FUN_08ccc7c4");
int f_08ccc7c4(int a0, int a1, int a2)
{
    int t1, t2, t3;
    t1 = FUN_08ccb6cc(a0, a1);
    if ((t1 == 0)) {
        t3 = 0;
        goto L4;
    }
    t2 = FUN_08ccbe40(a0);
    if ((t2 == 0))
        goto L3;
    return FUN_08ccc784(a0, t2, a1, a2);
L3:
    t3 = 1;
L4:
    return t3;
}

void f_08cce540(int a0, int a1, int a2) __asm__("FUN_08cce540");
void f_08cce540(int a0, int a1, int a2)
{
    int t3;
    if (!(((a1 == 0) | (a2 == 0)) == 0))
        goto L3;
    if ((a0 == 0))
        goto L3;
    t3 = FUN_0804cc08(a2);
    FUN_08cce368(a0, a1, (-t3 + 120), (a2 + t3));
    return;
L3:
    ;
}

int f_08cdc4fc(int a0, int a1) __asm__("FUN_08cdc4fc");
int f_08cdc4fc(int a0, int a1)
{
    if (!(F(a0, 0, int) == 1))
        goto L3;
    if ((F(a1, 0, char) >= 0))
        goto L3;
    return FUN_08cdc4c8(a0, a1);
L3:
    return 1;
}

int f_08cdf744(int a0) __asm__("FUN_08cdf744");
int f_08cdf744(int a0)
{
    int t1;
    FUN_080b570c_v((int)d_09a5ae6c);
    t1 = F((int)d_09a5ae68, 0, int);
    if (((unsigned)F((int)d_09a5ae68, 0, int) > (unsigned)15))
        goto L2;
    F(((int)d_09d0b3cc + (t1 << 2)), 0, int) = a0;
    F((int)d_09a5ae68, 0, int) = (t1 + 1);
L2:
    return FUN_080b5744((int)d_09a5ae6c);
}

int f_0924f6ec(int a0, int a1) __asm__("FUN_0924f6ec");
int f_0924f6ec(int a0, int a1)
{
    int t1;
    t1 = (unsigned short)F(a0, 14, short);
    if ((F(a0, 14, short) == -1))
        goto L2;
    return FUN_0925043c(a1, (t1 + 1072955392));
L2:
    return 0;
}
