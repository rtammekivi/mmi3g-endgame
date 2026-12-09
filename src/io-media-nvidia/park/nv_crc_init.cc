/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hc_Crc {
    unsigned width;
    unsigned poly;
    unsigned crc;
    unsigned init;
    int refin;
    int refout;
    unsigned xorout;
    unsigned mask;
    unsigned table[256];
};

void hc_crc_ctor2(hc_Crc *c, int bits, unsigned poly, unsigned init, int refin, int refout,
                  unsigned xorout) __asm__("FUN_0824b800");
void hc_crc_ctor2(hc_Crc *c, int bits, unsigned poly, unsigned init, int refin, int refout,
                  unsigned xorout)
{
    unsigned w = bits;
    if (w < 8)
        w = 8;
    else if (w > 32)
        w = 32;
    c->width = w;
    unsigned top = 1 << (w - 1);
    unsigned mask = (top << 1) - 1;
    c->xorout = xorout;
    c->crc = init;
    c->poly = poly & mask;
    c->mask = mask;
    c->init = init & mask;
    c->refin = refin;
    c->refout = refout;
    for (unsigned i = 0; i < 256; i++) {
        unsigned r = i << (w - 8);
        for (int j = 8; j; j--) {
            if (r & top)
                r = (r << 1) ^ c->poly;
            else
                r <<= 1;
        }
        c->table[i] = r & c->mask;
        __asm__ volatile ("" : : "r" (c));
    }
}
