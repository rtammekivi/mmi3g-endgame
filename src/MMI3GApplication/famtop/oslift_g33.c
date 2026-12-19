/* asmtree-cflags: -gcc=3.3 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09d89fd4[];
extern char s_09a0a728[];
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_0927a4c4_v() __asm__("FUN_0927a4c4");

int f_0927afd0(void *a0) __asm__("FUN_0927afd0");
int f_0927afd0(void *a0)
{
    int t1, t4;
    FUN_0927a4c4_v(a0);
    t1 = F(a0, 20, int);
    t4 = 0;
    if ((F(a0, 20, int) == 0))
        goto L3;
    t4 = 0;
    if (((((unsigned)F(t1, 68, int) >> 5) & 1) == 0))
        goto L3;
    t4 = 1;
L3:
    return t4;
}

int f_092f6528(void *a0, int a1) __asm__("FUN_092f6528");
int f_092f6528(void *a0, int a1)
{
    int fr[1];
    FUN_08079758_v((int)fr, (int)d_09d89fd4);
    if (((((unsigned)a1 >> 2) & 1) == 0))
        goto L2;
    F(a0, 5132, int) = 1;
L2:
    FUN_08079ddc_v((int)fr, (int)s_09a0a728, (((unsigned)a1 >> 2) & 1));
    FUN_0807970c_v((int)fr);
    return (((unsigned)a1 >> 2) & 1);
}
