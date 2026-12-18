/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804a660();

int SPMConvert_854(int a0, int a1) __asm__("FUN_080782e8");

int SPMConvert_854(int a0, int a1)
{
    int t3, t4, t5;
    if (!(((a0 == 0) | (a1 == 0)) == 0)) {
        t5 = 0;
        goto L2;
    }
    t3 = FUN_0804a660();
    t4 = (t3 == 0);
    t5 = t4;
L2:
    return t5;
}
