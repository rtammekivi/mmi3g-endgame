/* asmtree-cflags: -gcc=3.3 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09c90930[];
extern char s_0942d21c[];
int FUN_080dcebc();
int FUN_08277748();
int FUN_08d659c8();
int FUN_08eaae50();
void FUN_0828deb4_v() __asm__("FUN_0828deb4");
void FUN_0828ecb8_v() __asm__("FUN_0828ecb8");
void FUN_08296578_v() __asm__("FUN_08296578");
void FUN_08e832b0_v() __asm__("FUN_08e832b0");

int f_0825889c(int a0, int a1) __asm__("FUN_0825889c");
int f_0825889c(int a0, int a1)
{
    int fr[1];
    int t1, t3, t5, t6, t9;
    t1 = F(((a1 << 3) + a0), 4, short);
    t3 = F(((a1 << 3) + a0), 6, short);
    t5 = FUN_08eaae50(F(((a1 << 3) + a0), 6, short), F(((a1 << 3) + a0), 4, short));
    t9 = t5;
    if (!((t5 & 6) == 2))
        goto L4;
    t6 = FUN_08277748(t1, t3, 2, (int)fr);
    t9 = t5;
    if (!(t6 == 0))
        goto L4;
    t9 = t5;
    if (((((unsigned)F((int)fr, 0, int) >> 1) & 1) == 0))
        goto L4;
    t9 = (t5 | 4);
L4:
    return t9;
}

int f_08259954(void *a0, void *a1) __asm__("FUN_08259954");
int f_08259954(void *a0, void *a1)
{
    int t1, t2, t4;
    t1 = FUN_08d659c8();
    if ((t1 == 0)) {
        t4 = 0;
        goto L4;
    }
    t2 = F(t1, 0, int);
    if (!((F(t1, 0, int) & 16777216) == 0))
        goto L3;
    FUN_08e832b0_v((int)d_09c90930, (int)s_0942d21c, a1, (t2 & 16777215));
L3:
    F(t1, 0, int) = (F(t1, 0, int) | 16777216);
    t4 = 1;
L4:
    return t4;
}

void f_0825c42c(void *a0, void *a1) __asm__("FUN_0825c42c");
void f_0825c42c(void *a0, void *a1)
{
    int t3;
    if (((!(F(a0, 12, int) == 0) & !(a1 == 0)) == 0))
        goto L3;
    t3 = FUN_080dcebc();
    if ((t3 == 0))
        goto L3;
    F(t3, 0, int) = (F(t3, 0, int) - 1);
L3:
    ;
}

void f_0825c460(void *a0, void *a1) __asm__("FUN_0825c460");
void f_0825c460(void *a0, void *a1)
{
    int t3;
    if (((!(F(a0, 12, int) == 0) & !(a1 == 0)) == 0))
        goto L3;
    t3 = FUN_080dcebc();
    if ((t3 == 0))
        goto L3;
    F(t3, 0, int) = (F(t3, 0, int) + 1);
L3:
    ;
}

int f_0828ed98(void *a0, void *a1, void *a2, void *a3, char a4) __asm__("FUN_0828ed98");
int f_0828ed98(void *a0, void *a1, void *a2, void *a3, char a4)
{
    int t1, t3;
    if ((a4 == 0)) {
        t3 = 0;
        goto L3;
    }
    t1 = (a0 + 112);
    if (!((F(t1, 20, int) & 4194304) == 0)) {
        t3 = 0;
        goto L3;
    }
    FUN_0828deb4_v(a0, a2, a3, 20);
    FUN_0828ecb8_v(a0, a2, a3);
    t3 = 1;
L3:
    return t3;
}

int f_082968a8(void *a0) __asm__("FUN_082968a8");
int f_082968a8(void *a0)
{
    int t5;
    if (!(F(a0, 252, int) == 0))
        goto L2;
    FUN_08296578_v(a0);
L2:
    t5 = 0;
    if (((((unsigned)F(a0, 4, int) >> 19) & 1) == 0))
        goto L5;
    t5 = 0;
    if ((F(a0, 252, int) == 0))
        goto L5;
    t5 = 1;
L5:
    return t5;
}
