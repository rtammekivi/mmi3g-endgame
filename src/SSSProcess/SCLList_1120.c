/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048168();
int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

int SCLList_1120(int a0) __asm__("FUN_08091e38");

int SCLList_1120(int a0)
{
    int t2, t4;
    t4 = 0;
    if ((a0 == 0))
        goto L2;
    if ((F(a0, 0, int) == 0))
        goto L3;
L2:
    t4 = 1;
    goto L6;
L3:
    t2 = FUN_08048168(1, 24);
    if (!(t2 == 0))
        goto L5;
    t4 = 2;
    goto L6;
L5:
    F(t2, 4, int) = 0;
    F(t2, 0, int) = 2;
    F(t2, 8, int) = 2;
    F(t2, 12, int) = 0;
    F(t2, 16, int) = 0;
    F(t2, 20, int) = 0;
    F(a0, 0, int) = t2;
L6:
    return t4;
}

int SCLList_1121(int a0) __asm__("FUN_08091e88");

int SCLList_1121(int a0)
{
    int t1, t4;
    t4 = 0;
    if ((a0 == 0))
        goto L2;
    t1 = F(a0, 0, int);
    if (!(F(a0, 0, int) == 0))
        goto L3;
L2:
    t4 = 3;
    goto L4;
L3:
    FUN_08049454_v(t1);
    F(a0, 0, int) = 0;
L4:
    return t4;
}
