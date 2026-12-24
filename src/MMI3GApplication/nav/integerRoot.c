/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
extern const signed char bitNumbers[] __asm__("s_09a1c780");

int highestBit(unsigned value) __asm__("FUN_09382e3c");
unsigned roundedRoot(unsigned value) __asm__("FUN_09382e7c");

int highestBit(unsigned value)
{
    int bit = 0;
    if (value != (value & 0xffff)) {
        value >>= 16;
        bit = 16;
    }
    if (value != (value & 0xff)) {
        bit += 8;
        value >>= 8;
    }
    if (value > 15) {
        bit += 4;
        value >>= 4;
    }
    return bit + bitNumbers[value];
}

unsigned roundedRoot(unsigned value)
{
    int shift = highestBit(value) / 2;
    unsigned bit = 1 << (shift * 2);
    value -= bit;
    unsigned root = bit;
    while (--shift >= 0) {
        bit >>= 2;
        unsigned next = bit + root;
        root >>= 1;
        if (next <= value) {
            value -= next;
            root |= bit;
        }
    }
    if (root < value)
        root++;
    return root;
}
