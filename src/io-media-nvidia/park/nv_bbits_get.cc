/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
enum gv_maskv { gv_mask_max = 0xffffffffu };
extern const gv_maskv gv_mask[] __asm__("d_082bec08");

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
    unsigned v;
    if (__builtin_expect(n <= (unsigned)left, 1)) {
        int l = left - n;
        v = (buf[bytepos] >> l) & gv_mask[n];
        left = l;
    } else {
        v = buf[bytepos++] & gv_mask[left];
        unsigned r = n - left;
        v <<= r;
        unsigned q = r;
        if (r > 8) {
            unsigned w = 8;
            do {
                unsigned t = q - 8;
                unsigned c = buf[bytepos++];
                v |= c << t;
                q = t;
            } while (q > w);
            r = q;
        }
        left = 8 - r;
        v |= buf[bytepos] >> left;
    }
    return v;
}
