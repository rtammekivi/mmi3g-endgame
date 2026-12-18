/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

void TtsUtil_1770(int a0) __asm__("FUN_080cbc64");

void TtsUtil_1770(int a0)
{
    int t1;
    if ((a0 == 0))
        goto L4;
    t1 = F(a0, 88, int);
    if ((F(a0, 88, int) == 0))
        goto L3;
    FUN_08049454_v(t1);
L3:
    F(a0, 80, int) = 0;
    F(a0, 84, int) = 0;
    F(a0, 88, int) = 0;
    F(a0, 92, int) = 0;
    F(a0, 96, int) = 0;
    F(a0, 100, int) = 0;
    F(a0, 104, int) = 0;
    F(a0, 108, int) = 0;
    F(a0, 112, int) = 0;
    F(a0, 116, int) = 0;
    F(a0, 120, int) = 0;
L4:
    ;
}
