/* asmtree-cflags: -gcc=3.3 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_096ef270[];
extern char d_099fc16c[];
int FUN_0896cbc0();
void FUN_0807e414_v() __asm__("FUN_0807e414");
void FUN_08967e58_v() __asm__("FUN_08967e58");
void FUN_0896ca54_v() __asm__("FUN_0896ca54");
void FUN_0896e9e8_v() __asm__("FUN_0896e9e8");
void FUN_092a6114_v() __asm__("FUN_092a6114");

void f_0896cc48(int a0) __asm__("FUN_0896cc48");
void f_0896cc48(int a0)
{
    int t7, t8, t9, t12;
    F(a0, 0, int) = (int)d_096ef270;
    if (!(F(a0, 24, int) > 0)) {
        t12 = a0;
        goto L4;
    }
    t7 = a0;
L1:
    t8 = FUN_0896cbc0((t7 + 24));
    t9 = F(t8, 0, int);
    if ((F(t8, 0, int) == 0))
        goto L3;
    ((void (*)())F(F(t9, 0, int), 4, int))(t9);
L3:
    FUN_0896ca54_v((t7 + 24));
    if ((F(t7, 24, int) > 0))
        goto L1;
    t12 = t7;
L4:
    FUN_08967e58_v((t12 + 24));
    FUN_0896e9e8_v(t12);
}

void f_0896ccb0(int a0) __asm__("FUN_0896ccb0");
void f_0896ccb0(int a0)
{
    int t7, t8, t9, t12;
    F(a0, 0, int) = (int)d_096ef270;
    if (!(F(a0, 24, int) > 0)) {
        t12 = a0;
        goto L4;
    }
    t7 = a0;
L1:
    t8 = FUN_0896cbc0((t7 + 24));
    t9 = F(t8, 0, int);
    if ((F(t8, 0, int) == 0))
        goto L3;
    ((void (*)())F(F(t9, 0, int), 4, int))(t9);
L3:
    FUN_0896ca54_v((t7 + 24));
    if ((F(t7, 24, int) > 0))
        goto L1;
    t12 = t7;
L4:
    FUN_08967e58_v((t12 + 24));
    FUN_0896e9e8_v(t12);
}

void f_09270a98(int a0) __asm__("FUN_09270a98");
void f_09270a98(int a0)
{
    int t1, t6, t7, t8, t9;
    F(a0, 0, int) = (int)d_099fc16c;
    t1 = F(a0, 32, int);
    if ((F(a0, 32, int) == 0))
        goto L2;
    ((void (*)())F(F(t1, 0, int), 4, int))(t1);
    F(a0, 32, int) = 0;
L2:
    if ((F(a0, 28, int) == 0)) {
        t9 = a0;
        goto L6;
    }
    t6 = a0;
L3:
    t7 = F(t6, 28, int);
    t8 = F(F(t6, 28, int), 60, int);
    if ((F(t6, 28, int) == 0))
        goto L5;
    FUN_0807e414_v(t7);
L5:
    F(t6, 28, int) = t8;
    if (!(t8 == 0))
        goto L3;
    t9 = t6;
L6:
    FUN_092a6114_v(t9);
}
