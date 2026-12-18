/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080cd3f4();
void FUN_080cd3f4_v() __asm__("FUN_080cd3f4");

void TtsUtil_1803(int a0, int a1, int a2, int a3) __asm__("FUN_080cd5c0");

void TtsUtil_1803(int a0, int a1, int a2, int a3)
{
    FUN_080cd3f4_v(a0, a1, 0, (a2 - 1), a3);
}
