/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const unsigned gv_mask[] __asm__("d_082bec08");

struct gv_bits {
    const unsigned char *start;
    const unsigned char *ptr;
    long left;
    unsigned bits;
    unsigned cur;
    unsigned next;
    unsigned long val;

    gv_bits(const unsigned char *p, int n);
    ~gv_bits();
    unsigned get(unsigned n) __asm__("FUN_08231480");
    unsigned show(unsigned n) __asm__("FUN_08231520");
};

unsigned gv_bits::get(unsigned n)
{
    if (n <= bits) {
        bits -= n;
        val = cur >> bits;
        return val & gv_mask[n];
    }
    unsigned s = n - bits;
    val = s == 32 ? 0 : cur << s;
    unsigned w = *ptr++ << 24;
    w |= *ptr++ << 16;
    w |= *ptr++ << 8;
    w |= *ptr++;
    cur = w;
    left -= 4;
    bits = bits - n + 32;
    return (cur >> bits | val) & gv_mask[n];
}
