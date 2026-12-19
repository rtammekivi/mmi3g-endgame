/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_0947d888[];
extern char d_09a334cc[];
extern char s_094860d8[];
extern char s_09486100[];
extern char s_09488cb0[];
extern char s_0948f2e8[];
extern char s_0951aa94[];
int FUN_0805e7a0();
int FUN_0805e840();
int FUN_0807e738();
int FUN_08084cfc();
int FUN_08094afc();
int FUN_082f326c();
int FUN_082f6938();
int FUN_082f6b14();
int FUN_083907e4();
void FUN_08084cfc_v() __asm__("FUN_08084cfc");
void FUN_08094968_v() __asm__("FUN_08094968");
void FUN_08094a38_v() __asm__("FUN_08094a38");
void FUN_08094afc_v() __asm__("FUN_08094afc");
void FUN_082ce118_v() __asm__("FUN_082ce118");
void FUN_082ce950_v() __asm__("FUN_082ce950");
void FUN_082ceb50_v() __asm__("FUN_082ceb50");
void FUN_082cede8_v() __asm__("FUN_082cede8");
void FUN_082f3034_v() __asm__("FUN_082f3034");
void FUN_08304b30_v() __asm__("FUN_08304b30");
void FUN_08304bd8_v() __asm__("FUN_08304bd8");
void FUN_0839085c_v() __asm__("FUN_0839085c");
void FUN_08390870_v() __asm__("FUN_08390870");
void FUN_08e4d6b8_v() __asm__("FUN_08e4d6b8");
void FUN_08e85280_v() __asm__("FUN_08e85280");

void f_082cee70(void *a0) __asm__("FUN_082cee70");
void f_082cee70(void *a0)
{
    if ((F(a0, 208, int) == 0))
        goto L7;
    if ((F(a0, 672, int) == 0))
        goto L3;
    FUN_082ce950_v((a0 + 208));
L3:
    if ((F(a0, 372, char) == 0))
        goto L5;
    FUN_082ceb50_v((a0 + 372));
    FUN_082ce118_v((a0 + 372));
    FUN_082cede8_v((a0 + 372), 32);
L5:
    if ((F(a0, 522, char) == 0))
        goto L7;
    FUN_082ceb50_v((a0 + 522));
    FUN_082ce118_v((a0 + 522));
    FUN_082cede8_v((a0 + 522), 32);
    return;
L7:
    ;
}

void f_082f697c(void) __asm__("FUN_082f697c");
void f_082f697c(void)
{
    int t1;
    t1 = FUN_082f6938();
    if ((t1 == 0))
        goto L2;
    FUN_082f3034_v(t1);
    FUN_08e85280_v((int)d_0947d888, FUN_082f6b14);
    FUN_082f326c(t1);
    return;
L2:
    ;
}

void f_08304c3c(void *a0) __asm__("FUN_08304c3c");
void f_08304c3c(void *a0)
{
    FUN_08094a38_v((a0 + 324));
    if ((F(a0, 372, int) == 0))
        goto L2;
    F(a0, 376, int) = 2;
    FUN_08304bd8_v(a0, 2, (int)s_094860d8);
    return;
L2:
    FUN_08304bd8_v(a0, 2, (int)s_09486100);
    FUN_08094afc_v((a0 + 340), 1000, 1);
    FUN_08304b30_v(a0);
    FUN_08094afc_v((a0 + 356), F((int)d_09a334cc, 0, int), 1);
    F(a0, 372, int) = 2;
    FUN_08e4d6b8_v(F(a0, 292, int));
}

int f_083244f0(void *a0, void *a1) __asm__("FUN_083244f0");
int f_083244f0(void *a0, void *a1)
{
    if (((!(a1 == -1) & !(a1 == 512)) == 0))
        goto L4;
    if (((!(a1 == 1024) & !(a1 == 2048)) == 0))
        goto L4;
    if (((!(a1 == 4096) & !(a1 == 8192)) == 0))
        goto L4;
    return FUN_08084cfc(94, (int)s_09488cb0);
L4:
    F(a0, 8, int) = a1;
    return a1;
}

int f_08324564(void *a0, int a1) __asm__("FUN_08324564");
int f_08324564(void *a0, int a1)
{
    if (((!(a1 == -1) & (0 >= a1)) == 0))
        goto L2;
    return FUN_08084cfc(111, (int)s_09488cb0);
L2:
    F(a0, 12, int) = a1;
    return a1;
}

void f_08345f64(void *a0) __asm__("FUN_08345f64");
void f_08345f64(void *a0)
{
    int t1;
    t1 = (a0 + 68);
    FUN_0839085c_v(F(a0, 1620, int), -1073741819, (a0 + 36));
    if ((F(t1, 40, int) == 0))
        goto L2;
    FUN_0839085c_v(F(a0, 1620, int), -2147483648, (a0 + 36));
    FUN_0839085c_v(F(a0, 1620, int), -2147483646, (a0 + 36));
    FUN_0839085c_v(F(a0, 1620, int), -2147483645, (a0 + 36));
    FUN_0839085c_v(F(a0, 1620, int), -2147483647, (a0 + 36));
    FUN_0839085c_v(F(a0, 1620, int), -2147483644, (a0 + 36));
    return;
L2:
    ;
}

int f_083463e0(void *a0) __asm__("FUN_083463e0");
int f_083463e0(void *a0)
{
    int t1;
    t1 = (a0 + 68);
    FUN_08390870_v(F(a0, 1620, int), -1073741819, (a0 + 36));
    if ((F(t1, 40, int) == 0))
        goto L2;
    FUN_08390870_v(F(a0, 1620, int), -2147483648, (a0 + 36));
    FUN_08390870_v(F(a0, 1620, int), -2147483646, (a0 + 36));
    FUN_08390870_v(F(a0, 1620, int), -2147483645, (a0 + 36));
    FUN_08390870_v(F(a0, 1620, int), -2147483647, (a0 + 36));
L2:
    return FUN_083907e4((int)s_0948f2e8);
}

int f_083f070c(void *a0, void *a1) __asm__("FUN_083f070c");
int f_083f070c(void *a0, void *a1)
{
    int t1, t3, t4;
    t1 = (a1 + 64);
    if (!(F(t1, 24, int) == 0))
        goto L6;
    if (!(a0 == 0)) {
        t3 = (a0 + 12);
        goto L3;
    }
    t3 = 0;
L3:
    t4 = FUN_0807e738(16);
    if ((t4 == 0))
        goto L5;
    FUN_08094968_v(t4, t3);
L5:
    F(t1, 24, int) = t4;
L6:
    return FUN_08094afc(F(t1, 24, int), 1, 1);
}

void f_08441060(void *a0, void *a1, void *a2) __asm__("FUN_08441060");
void f_08441060(void *a0, void *a1, void *a2)
{
    int t1;
    int (*fp1)();
    t1 = FUN_0805e840(a2, 1);
    if (!(t1 == 0))
        goto L2;
    FUN_08084cfc_v(225, (int)s_0951aa94);
    return;
L2:
    F(a1, 16, int) = 0;
    ((int (*)())F(F(a1, 4, int), 20, int))((a1 + 4), t1, a2);
    ((void (*)())(fp1 = FUN_0805e7a0))(t1);
}
