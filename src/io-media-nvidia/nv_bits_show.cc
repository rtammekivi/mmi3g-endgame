/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const unsigned gv_mask[] __asm__("d_082bec08");

struct gv_bits {
    const unsigned char *start;
    const unsigned char *ptr;
    int left;
    unsigned bits;
    unsigned cur;
    unsigned long next;
    unsigned val;

    gv_bits(const unsigned char *p, int n);
    ~gv_bits();
    unsigned get(unsigned n) __asm__("FUN_08231480");
    unsigned show(unsigned n) __asm__("FUN_08231520");
};

unsigned gv_bits::show(unsigned n)
{
    if (n <= bits) {
        val = cur >> (bits - n);
        return val & gv_mask[n];
    }
    val = cur << (n - bits);
    const unsigned char *p = ptr;
    next = p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
    return (next >> (bits - n + 32) | val) & gv_mask[n];
}
