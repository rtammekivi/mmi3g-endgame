/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

void ExportChannel_2061(int a0) __asm__("FUN_080e61b0");

void ExportChannel_2061(int a0)
{
    int t1;
    if ((a0 == 0))
        goto L3;
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L3;
    FUN_08049454_v(t1);
    F(a0, 0, int) = 0;
L3:
    ;
}
