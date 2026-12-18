/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2582(int a0) __asm__("FUN_0810e7ec");

int DsrPhase_2582(int a0)
{
    return (F(a0, 8, int) + 1);
}
