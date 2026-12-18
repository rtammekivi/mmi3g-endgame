/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a7110();

void EncoderWbe11_1497(int a0, int a1, int a2) __asm__("FUN_080a8028");

void EncoderWbe11_1497(int a0, int a1, int a2)
{
    FUN_080a7110(a0, a1, (a2 == 0));
}
