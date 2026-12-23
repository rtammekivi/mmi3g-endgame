/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: __udivdi3_i4=0x0804c428 */
unsigned takeDecimalDigit(unsigned long long *value) __asm__("FUN_08e861f4");
unsigned takeHexDigit(unsigned long long *value) __asm__("FUN_08e86284");

unsigned takeDecimalDigit(unsigned long long *value)
{
    unsigned long long number = *value;
    unsigned low = number;
    if (low == number) {
        unsigned small = number;
        *value = small / 10;
        return small - small / 10 * 10;
    }
    *value = number / 10;
    return number - number / 10 * 10;
}

unsigned takeHexDigit(unsigned long long *value)
{
    unsigned long long number = *value;
    *value = number >> 4;
    return number & 15;
}
