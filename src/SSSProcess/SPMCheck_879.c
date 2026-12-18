/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048aec();
int FUN_080491b4();

int SPMCheck_879(int a0) __asm__("FUN_08079a20");

int SPMCheck_879(int a0)
{
    int t1, t2, t3, t4;
    if ((a0 == 0)) {
        t4 = 0;
        goto L3;
    }
    t1 = FUN_08048aec();
    if (!(t1 == 0)) {
        t4 = 0;
        goto L3;
    }
    t2 = FUN_080491b4(a0);
    t3 = (t2 == 0);
    t4 = t3;
L3:
    return t4;
}
