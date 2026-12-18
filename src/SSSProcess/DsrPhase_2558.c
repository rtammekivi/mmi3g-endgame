/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2558(int a0) __asm__("FUN_0810d674");

int DsrPhase_2558(int a0)
{
    F(a0, 20, int) = F(a0, 4, int);
    return 0;
}
