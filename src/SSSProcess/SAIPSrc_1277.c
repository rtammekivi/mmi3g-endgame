/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_0815b128[];
extern char s_0815b18c[];
int FUN_08049e10();
int FUN_0804a21c();
int FUN_0809ae5c();

int SAIPSrc_1277(int a0, int a1) __asm__("FUN_0809b368");

int SAIPSrc_1277(int a0, int a1)
{
    int fr[2];
    int t3, t4, t7, t8;
    F((int)fr, 4, int) = 0;
    F((int)fr, 0, int) = 0;
    if (!(((a0 == 0) | (a1 == 0)) == 0)) {
        t8 = 3;
        goto L4;
    }
    t3 = FUN_0804a21c(a1, (int)s_0815b128, (int)fr);
    if (!(t3 == 0)) {
        t8 = 3;
        goto L4;
    }
    t4 = FUN_08049e10(a1, (int)s_0815b18c, ((int)fr + 4));
    if (!(t4 == 0)) {
        t8 = 3;
        goto L4;
    }
    t7 = FUN_0809ae5c(a0, F((int)fr, 0, int), F((int)fr, 4, int));
    t8 = t7;
L4:
    return t8;
}
