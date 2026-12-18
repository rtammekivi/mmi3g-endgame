/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void EncoderWbe11_1511(int a0) __asm__("FUN_080a90d0");

void EncoderWbe11_1511(int a0)
{
    F(a0, 1340, int) = 1;
}
