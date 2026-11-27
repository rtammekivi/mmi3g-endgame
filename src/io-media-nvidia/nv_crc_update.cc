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

unsigned hc_crc_reflect(hc_Crc *c, unsigned v, unsigned bits) __asm__("FUN_0824ba00");

static inline void hc_crc_byte_i(hc_Crc *c, unsigned char b)
{
    if (c->refin)
        b = hc_crc_reflect(c, b, 8);
    c->crc = c->table[(unsigned char)(b ^ (c->crc >> (c->width - 8)))] ^ (c->crc << 8);
}

void hc_crc_byte(hc_Crc *c, unsigned char b) __asm__("FUN_0824b8c0");
void hc_crc_byte(hc_Crc *c, unsigned char b)
{
    hc_crc_byte_i(c, b);
}

void hc_crc_update(hc_Crc *c, const unsigned char *p, int n) __asm__("FUN_0824b920");
void hc_crc_update(hc_Crc *c, const unsigned char *p, int n)
{
    for (unsigned i = 0; i < (unsigned)n; i++)
        hc_crc_byte_i(c, p[i]);
}

unsigned hc_crc_get(hc_Crc *c) __asm__("FUN_0824b9a0");
unsigned hc_crc_get(hc_Crc *c)
{
    unsigned v = c->crc;
    if (c->refout)
        v = hc_crc_reflect(c, v, c->width);
    return (v ^ c->xorout) & c->mask;
}

void hc_crc_reset(hc_Crc *c) __asm__("FUN_0824b9e0");
void hc_crc_reset(hc_Crc *c)
{
    c->crc = c->init;
}

unsigned hc_crc_reflect(hc_Crc *c, unsigned v, unsigned bits)
{
    unsigned r = 0;
    for (unsigned i = 0; i < bits; i++) {
        if (v & 1)
            r |= 1 << (bits - 1 - i);
        v >>= 1;
    }
    return r;
}
