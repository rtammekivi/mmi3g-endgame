/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08047d08();

void DsrParam_2442(int a0) __asm__("FUN_08105314");

void DsrParam_2442(int a0)
{
    int fr[1];
    F((int)fr, 0, int) = a0;
    FUN_08047d08((int)fr);
}
