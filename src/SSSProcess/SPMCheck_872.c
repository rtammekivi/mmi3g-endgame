/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080792e0();

void SPMCheck_872(int a0, int a1) __asm__("FUN_0807933c");

void SPMCheck_872(int a0, int a1)
{
    int fr[1];
    FUN_080792e0(a0, a1, (int)fr);
}
