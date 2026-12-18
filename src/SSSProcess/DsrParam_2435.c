/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char d_0817fe18[];
extern char d_08180ad0[];
int FUN_081052bc();

void DsrParam_2435(void) __asm__("FUN_08105230");

void DsrParam_2435(void)
{
    int t2;
    if (!(F((int)d_0817fe18, 0, int) == 0))
        goto L2;
    t2 = FUN_081052bc((int)d_08180ad0, 256);
    F((int)d_0817fe18, 0, int) = t2;
L2:
    ;
}
