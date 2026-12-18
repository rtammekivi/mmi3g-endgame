/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void EncoderWbe11_1457(int a0) __asm__("FUN_080a72e4");

void EncoderWbe11_1457(int a0)
{
    if ((a0 == 0))
        goto L2;
    F(a0, 12, int) = (F(a0, 12, int) + 1);
L2:
    ;
}
