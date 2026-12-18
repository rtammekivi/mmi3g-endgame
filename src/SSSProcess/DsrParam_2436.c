/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_081052ec();
int FUN_08105300();
int FUN_08105314();

void DsrParam_2436(void) __asm__("FUN_08105264");

void DsrParam_2436(void)
{
    int t1;
    t1 = F(135790104, 0, int);
    F(135790104, 0, int) = 0;
    FUN_08105314(t1);
}

void DsrParam_2437(void) __asm__("FUN_08105284");

void DsrParam_2437(void)
{
    FUN_081052ec(F(135790104, 0, int));
}

void DsrParam_2438(void) __asm__("FUN_081052a0");

void DsrParam_2438(void)
{
    FUN_08105300(F(135790104, 0, int));
}
