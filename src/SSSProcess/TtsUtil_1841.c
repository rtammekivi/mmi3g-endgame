/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080d3574();

void TtsUtil_1841(int a0) __asm__("FUN_080d35fc");

void TtsUtil_1841(int a0)
{
    FUN_080d3574(a0, 1);
}
