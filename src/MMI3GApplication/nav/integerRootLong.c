/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

enum { LongHalf = 16 };

extern const unsigned long long g_powers[] __asm__("d_09a1c790");

int highestBit(unsigned value) __asm__("FUN_09382e3c");
unsigned roundedRoot(unsigned value) __asm__("FUN_09382e7c");
unsigned roundedLongRoot(long long value) __asm__("FUN_09382efc");

unsigned roundedLongRoot(long long value)
{
    const unsigned long long *power;
    unsigned long long rest;
    unsigned long long bit;
    unsigned long long root;
    int index;
    if (value <= 0)
        return 0;
    if ((unsigned)value == value)
        return roundedRoot(value);
    rest = value;
    index = highestBit((unsigned long long)value >> 32) / 2;
    index += LongHalf;
    power = &g_powers[index];
    bit = *power;
    rest -= bit;
    root = bit;
    while (power != g_powers) {
        unsigned long long sum;
        bit = *--power;
        sum = bit + root;
        root >>= 1;
        if (sum <= rest) {
            rest -= sum;
            root |= bit;
        }
    }
    if (root < rest)
        root++;
    return root;
}
