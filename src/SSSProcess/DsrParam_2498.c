/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804ae78();
int FUN_08108488();

int DsrParam_2498(void) __asm__("FUN_08108b34");

int DsrParam_2498(void)
{
    int t1, t2;
    t1 = FUN_0804ae78();
    if (!(t1 >= 0)) {
        t2 = 54021;
        goto L2;
    }
    t2 = 0;
L2:
    return t2;
}

void DsrParam_2499(int a0, int a1) __asm__("FUN_08108b58");

void DsrParam_2499(int a0, int a1)
{
    FUN_08108488(a0, a1, 8);
}
