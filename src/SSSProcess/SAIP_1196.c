/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0809a144();

int SAIP_1196(int a0) __asm__("FUN_080985e4");

int SAIP_1196(int a0)
{
    int t2, t3;
    if ((a0 == 0)) {
        t3 = 3;
        goto L2;
    }
    t2 = FUN_0809a144(F(a0, 176, int));
    t3 = t2;
L2:
    return t3;
}
