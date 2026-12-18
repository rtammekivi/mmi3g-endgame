/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void DsrPhase_2513(int a0, int a1) __asm__("FUN_0810b13c");

void DsrPhase_2513(int a0, int a1)
{
    F(a0, 780, int) = a1;
}
