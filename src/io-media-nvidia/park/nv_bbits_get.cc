/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const unsigned gv_mask[] __asm__("d_082bec08");

struct gv_bbits {
    const unsigned char *buf;
    unsigned size;
    unsigned bitpos;
    unsigned long bytepos;
    int left;

    gv_bbits(const unsigned char *p, unsigned n);
    ~gv_bbits();
    unsigned get(unsigned n) __asm__("FUN_082318a0");
    void skip(unsigned n);
    void align();
    unsigned tell();
    unsigned show(unsigned n);
    void reset(const unsigned char *p, unsigned n);
    int seek(unsigned n);
};

unsigned gv_bbits::get(unsigned n)
{
    bitpos += n;
    if (left == 0) {
        left = 8;
        bytepos++;
    }
    if (__builtin_expect(n <= (unsigned)left, 1)) {
        left -= n;
        return (buf[bytepos] >> left) & gv_mask[n];
    }
    unsigned v = buf[bytepos++] & gv_mask[left];
    register unsigned r __asm__("r8") = n - left;
    v <<= r;
    unsigned w = 8;
    ; goto mt1; for (;;) { v |= buf[bytepos++] << (r - 8);   r -= 8; mt1: if (!( r > w)) break; }
    left = 8 - r;
    __asm__ volatile ("" : : "r" (left));
    v |= buf[bytepos] >> left;
    __asm__ volatile ("" : : "r" (v));
    return v;
}
