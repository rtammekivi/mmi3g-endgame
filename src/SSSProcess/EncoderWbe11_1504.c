/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a7e88();
void FUN_080a7e88_v() __asm__("FUN_080a7e88");

void EncoderWbe11_1504(int a0, int a1) __asm__("FUN_080a85dc");

void EncoderWbe11_1504(int a0, int a1)
{
    int t2, t3, t6;
    FUN_080a7e88_v();
    t2 = (F(a0, 80, int) << 2);
    t3 = F(a0, 76, int);
    F(a0, 136, int) = a1;
    F(a0, 88, int) = (t3 + t2);
    t6 = F((F(F(a0, 68, int), 8, int) + (a1 * 20)), 0, int);
    F(a0, 116, int) = F((F(F(a0, 68, int), 8, int) + (a1 * 20)), 0, int);
    F(a0, 112, int) = t6;
    F(a0, 128, int) = 2;
    F(a0, 120, int) = F(a0, 64, int);
}
