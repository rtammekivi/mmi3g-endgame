/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void SAIPDevCBData_2415(int a0, int a1) __asm__("FUN_08104204");

void SAIPDevCBData_2415(int a0, int a1)
{
    F(a0, 84, int) = a1;
}
