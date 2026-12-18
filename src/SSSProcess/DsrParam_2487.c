/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrParam_2487(int a0, int a1) __asm__("FUN_0810816e");

int DsrParam_2487(int a0, int a1)
{
    return (F(a0, 24, int) + (a1 << 2));
}
