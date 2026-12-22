/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
unsigned integerSquareRoot(unsigned value) __asm__("FUN_08ca8cc8");
int integerSquareRoot(long long value) __asm__("FUN_08ca8d4c");
extern const char highestBit[] __asm__("d_0981bcbc");
extern const long long powersOfFour[] __asm__("d_0981bccc");

unsigned integerSquareRoot(unsigned value)
{
    unsigned rest = value;
    int shift = 0;
    if (rest != static_cast<unsigned short>(rest)) {
        shift = 16;
        rest >>= 16;
    }
    if (rest != static_cast<unsigned char>(rest)) {
        shift += 8;
        rest >>= 8;
    }
    if (rest > 15) {
        shift += 4;
        rest >>= 4;
    }
    int half = (highestBit[rest] + shift) / 2;
    unsigned bit = 1 << (half * 2);
    value -= bit;
    unsigned root = bit;
    for (int i = half - 1; i >= 0; i--) {
        bit >>= 2;
        unsigned trial = bit + root;
        root >>= 1;
        if (trial <= value) {
            value -= trial;
            root |= bit;
        }
    }
    if (root < value)
        root++;
    return root;
}

int integerSquareRoot(long long value)
{
    if (value <= 0)
        return 0;
    if (static_cast<unsigned>(value) == value)
        return integerSquareRoot(static_cast<unsigned>(value));
    unsigned rest = value >> 32;
    int shift = 0;
    if (rest != static_cast<unsigned short>(rest)) {
        shift = 16;
        rest >>= 16;
    }
    if (rest != static_cast<unsigned char>(rest)) {
        shift += 8;
        rest >>= 8;
    }
    if (rest > 15) {
        shift += 4;
        rest >>= 4;
    }
    int half = (highestBit[rest] + shift) / 2 + 16;
    const long long *power = &powersOfFour[half];
    long long bit = *power;
    value -= bit;
    long long root = bit;
    while (power != powersOfFour) {
        bit = *--power;
        long long trial = bit + root;
        root >>= 1;
        if (trial <= value) {
            value -= trial;
            root |= bit;
        }
    }
    if (root < value)
        root++;
    return root;
}
