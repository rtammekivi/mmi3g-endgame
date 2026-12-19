/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09cfa21c[];
extern char d_09cfd0f4[];
extern char s_09613cfc[];
extern char s_096604ec[];
void FUN_08077774_v() __asm__("FUN_08077774");
void FUN_08078040_v() __asm__("FUN_08078040");
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_08305d40_v() __asm__("FUN_08305d40");
void FUN_08328da4_v() __asm__("FUN_08328da4");
void FUN_087c3114_v() __asm__("FUN_087c3114");
void FUN_0882ffe4_v() __asm__("FUN_0882ffe4");

void f_087c31ac(void *a0, void *a1) __asm__("FUN_087c31ac");
void f_087c31ac(void *a0, void *a1)
{
    int fr[4];
    FUN_08079758_v((int)fr, (int)d_09cfa21c);
    FUN_08328da4_v(((int)fr + 4), F(a1, 0, int), F(a1, 4, int));
    FUN_08078040_v(((int)fr + 12), (int)s_09613cfc);
    FUN_087c3114_v((a0 + 1780), F(a0, 1032, int), ((int)fr + 12), 0, -1, 0, 0, ((int)fr + 4), -1);
    FUN_08077774_v(((int)fr + 12));
    FUN_08305d40_v(((int)fr + 4));
    FUN_0807970c_v((int)fr);
}

void f_08830e9c(void *a0, void *a1, int a2, int a3) __asm__("FUN_08830e9c");
void f_08830e9c(void *a0, void *a1, int a2, int a3)
{
    int fr[1];
    int t2, t3, t5;
    FUN_08079758_v((int)fr, (int)d_09cfd0f4);
    FUN_08079ddc_v((int)fr, (int)s_096604ec, a2, F(a0, 464, int));
    t2 = F(a0, 464, int);
    F(a0, 456, int) = a2;
    F(a0, 472, int) = a1;
    F(a0, 452, int) = (a3 + a2);
    if (((unsigned)t2 >= (unsigned)a2)) {
        t3 = a2;
        goto L2;
    }
    t3 = t2;
L2:
    t5 = F(a0, 472, int);
    F(a0, 460, int) = (F(a0, 460, int) - t3);
    F(a0, 456, int) = (F(a0, 456, int) - t3);
    FUN_0882ffe4_v(F(a0, 336, int), t5, t3);
    F(a0, 472, int) = (F(a0, 472, int) + t3);
    FUN_0807970c_v((int)fr);
}
