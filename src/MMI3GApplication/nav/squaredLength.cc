/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
int squaredLength(int x, int y) __asm__("FUN_08f3c8ec");

static inline long long multiply(long long left, long long right)
{
    return left * right;
}

int squaredLength(int x, int y)
{
    long long sum = multiply(x, x) + multiply(y, y);
    int result = (int)sum;
    long long wideResult = result;
    if (wideResult != sum)
        return 0x7fffffff;
    return result;
}
