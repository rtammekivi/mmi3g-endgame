/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: */
int integerSquareRoot(unsigned value) __asm__("FUN_08ca8d38");
int integerSquareRoot(long long value) __asm__("FUN_08ca8d4c");
int vectorLength(int dx, int dy) __asm__("FUN_08ca837c");

static inline int isSet(int value)
{
    if (value)
        return 1;
    return 0;
}

static inline long long square(int value)
{
    long long result = value;
    result *= value;
    return result;
}

int vectorLength(int dx, int dy)
{
    int x = dx;
    if (isSet(dy))
        ;
    x = __builtin_abs(x);
    dy = __builtin_abs(dy);
    if ((short)x == x && (short)dy == dy) {
        if (dy == x)
            return ((unsigned)x * 0x16a0a + 0x7fff) >> 16;
        return integerSquareRoot((unsigned)(x * x + dy * dy));
    }
    return integerSquareRoot(square(x) + square(dy));
}
