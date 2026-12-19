/* asmtree-cflags: -gcc=3.3 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09cda754[];
extern char s_09489180[];
extern char s_094fc668[];
int FUN_0807e738();
int FUN_08334318();
int FUN_08f7447c();
void FUN_08064d54_v() __asm__("FUN_08064d54");
void FUN_08077774_v() __asm__("FUN_08077774");
void FUN_08078040_v() __asm__("FUN_08078040");
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_083dd82c_v() __asm__("FUN_083dd82c");
void FUN_083e82bc_v() __asm__("FUN_083e82bc");

int f_08326924(void *a0, void *a1, void *a2) __asm__("FUN_08326924");
int f_08326924(void *a0, void *a1, void *a2)
{
    int fr[1];
    int t3, t8, t12;
    t3 = ((int (*)())F(F(a0, 0, int), 24, int))();
    if ((t3 == 0)) {
        t12 = 0;
        goto L5;
    }
    if (((!(a1 == 0) & !(a2 == 0)) == 0)) {
        t12 = 0;
        goto L5;
    }
    t8 = ((int (*)())F(F(a0, 0, int), 28, int))(a0, (int)s_09489180, a1, a2);
    if ((t8 == 0))
        goto L4;
    FUN_08078040_v((int)fr, a2);
    FUN_08064d54_v((a0 + 60), (int)fr);
    FUN_08077774_v((int)fr);
L4:
    t12 = t8;
L5:
    return t12;
}

int f_0832bb38(void *a0, void *a1) __asm__("FUN_0832bb38");
int f_0832bb38(void *a0, void *a1)
{
    int fr[1];
    int t3, t4, t5, t6, t7;
    t3 = ((int (*)())F(F(a0, 0, int), 12, int))(a0, (int)fr);
    t4 = F((int)fr, 0, char);
    t7 = t3;
    if ((t3 == 0))
        goto L4;
    if (((unsigned char)t4 == 0))
        goto L3;
    t5 = FUN_08334318(a0);
    F(a1, 0, int) = t5;
    t6 = !(t5 == 0);
    t7 = t6;
    goto L4;
L3:
    F(a1, 0, int) = (unsigned char)t4;
    t7 = 1;
L4:
    return t7;
}

void f_083df398(void *a0, void *a1, void *a2) __asm__("FUN_083df398");
void f_083df398(void *a0, void *a1, void *a2)
{
    int fr[1];
    int t1, t3, t4, t5;
    FUN_08079758_v((int)fr, (int)d_09cda754);
    t1 = F(a1, 0, int);
    t3 = FUN_08f7447c(F(a2, 0, int));
    FUN_08079ddc_v((int)fr, (int)s_094fc668, (t1 + 17), t3);
    t4 = F(a0, 232, int);
    t5 = FUN_0807e738(40);
    if ((t5 == 0))
        goto L2;
    FUN_083e82bc_v(t5, a1, F(a2, 0, int));
L2:
    FUN_083dd82c_v(t4, t5);
    FUN_0807970c_v((int)fr);
}
