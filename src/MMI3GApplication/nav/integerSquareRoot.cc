/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
unsigned integerSquareRoot(unsigned value) __asm__("FUN_08ca8cc8");
extern const char highestBit[] __asm__("d_0981bcbc");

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
