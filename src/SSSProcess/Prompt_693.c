/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

int Prompt_693(int a0) __asm__("FUN_08061a4c");

int Prompt_693(int a0)
{
    int t1, t4;
    t4 = 0;
    if ((a0 == 0))
        goto L2;
    t1 = F(a0, 0, int);
    if (!(F(a0, 0, int) == 0))
        goto L3;
L2:
    t4 = 1;
    goto L4;
L3:
    F(t1, 8, int) = 0;
    F(t1, 16, int) = 0;
    F(t1, 0, int) = 0;
    F(t1, 12, int) = 0;
    F(t1, 4, int) = 0;
    F(t1, 24, int) = 0;
    F(t1, 32, int) = 0;
    F(t1, 36, int) = 0;
    F(t1, 28, int) = 0;
    FUN_08049454_v(t1);
    F(a0, 0, int) = 0;
L4:
    return t4;
}
