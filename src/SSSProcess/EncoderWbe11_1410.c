/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
void FUN_08049454_v() __asm__("FUN_08049454");

int EncoderWbe11_1410(int a0) __asm__("FUN_080a4a08");

int EncoderWbe11_1410(int a0)
{
    if ((a0 == 0))
        goto L2;
    FUN_08049454_v(F(a0, 0, int));
    F(a0, 0, int) = 0;
L2:
    return 0;
}
