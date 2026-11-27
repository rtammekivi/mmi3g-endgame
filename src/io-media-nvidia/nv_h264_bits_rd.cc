/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gb_bits {
    unsigned char *data;
    int x4;
    unsigned int pos;
};

unsigned int gb_peek14(gb_bits *b) __asm__("FUN_081daca0");
unsigned int gb_peek16(gb_bits *b) __asm__("FUN_081dace0");
unsigned int gb_u1a(gb_bits *b) __asm__("FUN_081dad20");
unsigned int gb_u9(gb_bits *b) __asm__("FUN_081dad60");
unsigned int gb_u1(gb_bits *b) __asm__("FUN_081dada0");
unsigned int gb_u2(gb_bits *b) __asm__("FUN_081dade0");
unsigned int gb_u3(gb_bits *b) __asm__("FUN_081dae20");
unsigned int gb_u4(gb_bits *b) __asm__("FUN_081dae60");
unsigned int gb_u5(gb_bits *b) __asm__("FUN_081daea0");
unsigned int gb_u6(gb_bits *b) __asm__("FUN_081daee0");
unsigned int gb_u7(gb_bits *b) __asm__("FUN_081daf20");
unsigned int gb_u8(gb_bits *b) __asm__("FUN_081daf60");
unsigned int gb_un(gb_bits *b, unsigned char n) __asm__("FUN_081dafa0");
int gb_expect(gb_bits *b, unsigned char n, unsigned int v) __asm__("FUN_081db000");
unsigned int gb_ue(gb_bits *b) __asm__("FUN_081db060");
int gb_se(gb_bits *b) __asm__("FUN_081db0e0");
unsigned int gb_te(gb_bits *b, int range) __asm__("FUN_081db120");
unsigned int gb_me(gb_bits *b, int inter, int chroma) __asm__("FUN_081db180");
unsigned int gb_and3(void *p, unsigned int x) __asm__("FUN_081db200");
unsigned int gb_shr2(void *p, unsigned int x) __asm__("FUN_081db220");
int gb_aligned(gb_bits *b) __asm__("FUN_081db240");

struct gb_ctx {
    char pad0[0x4ed0];
    int range;
    int value;
};

struct gb_parser {
    char pad0[68];
    gb_ctx c;
    char padc[0x7e0c - 68 - sizeof(gb_ctx)];
    gb_bits bs;
};

void gb_renorm(gb_parser *p) __asm__("FUN_081db260");
int gb_bypass(gb_parser *p) __asm__("FUN_081db320");

extern const unsigned char gb_cbp_tab[2][48] __asm__("gb_cbp_tab");
extern const unsigned char gb_cbp_tab0[2][17] __asm__("gb_cbp_tab0");
__asm__(".set gb_cbp_tab, 0x082ba300");
__asm__(".set gb_cbp_tab0, 0x082ba360");

unsigned int gb_peek14(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    return (((unsigned int)b->data[i] << 16 | b->data[i + 1] << 8 | b->data[i + 2]) >> (10 - (b->pos & 7))) & 0x3fff;
}

unsigned int gb_peek16(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    return (((unsigned int)b->data[i] << 16 | b->data[i + 1] << 8 | b->data[i + 2]) >> (8 - (b->pos & 7))) & 0xffff;
}

unsigned int gb_u1a(gb_bits *b)
{
    unsigned int v = (unsigned int)b->data[b->pos >> 3] >> (7 - (b->pos & 7));
    b->pos++;
    return v & 1;
}

unsigned int gb_u9(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = ((unsigned int)b->data[i] << 16 | b->data[i + 1] << 8 | b->data[i + 2]) >> (15 - (b->pos & 7));
    b->pos += 9;
    return v & 0x1ff;
}

unsigned int gb_u1(gb_bits *b)
{
    unsigned int v = (unsigned int)b->data[b->pos >> 3] >> (7 - (b->pos & 7));
    b->pos++;
    return v & 1;
}

unsigned int gb_u2(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (14 - (b->pos & 7))) & 3;
    b->pos += 2;
    return v;
}

unsigned int gb_u3(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (13 - (b->pos & 7))) & 7;
    b->pos += 3;
    return v;
}

unsigned int gb_u4(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (12 - (b->pos & 7))) & 15;
    b->pos += 4;
    return v;
}

unsigned int gb_u5(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (11 - (b->pos & 7))) & 31;
    b->pos += 5;
    return v;
}

unsigned int gb_u6(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (10 - (b->pos & 7))) & 63;
    b->pos += 6;
    return v;
}

unsigned int gb_u7(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (9 - (b->pos & 7))) & 127;
    b->pos += 7;
    return v;
}

unsigned int gb_u8(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = ((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (8 - (b->pos & 7));
    b->pos += 8;
    return v & 255;
}

static inline unsigned int gb_read(gb_bits *b, unsigned char n)
{
    unsigned int v = 0;
    if (n) {
        unsigned int i = b->pos >> 3;
        v = (unsigned int)b->data[i] << 24 | b->data[i + 1] << 16 | b->data[i + 2] << 8 | b->data[i + 3];
        v <<= b->pos & 7;
        b->pos += n;
        v >>= 32 - n;
    }
    return v;
}

unsigned int gb_un(gb_bits *b, unsigned char n)
{
    return gb_read(b, n);
}

int gb_expect(gb_bits *b, unsigned char n, unsigned int v)
{
    return gb_read(b, n);
}

unsigned int gb_ue(gb_bits *b)
{
    int z = -1;
    unsigned int bit;
    do {
        z++;
        bit = ((unsigned int)b->data[b->pos >> 3] >> (7 - (b->pos & 7))) & 1;
        b->pos++;
    } while (!bit);
    unsigned int m = 1 << z;
    return gb_read(b, z) + m - 1;
}

int gb_se(gb_bits *b)
{
    int k = gb_ue(b);
    if (k & 1)
        return (k + 1) >> 1;
    return -(k >> 1);
}

unsigned int gb_te(gb_bits *b, int range)
{
    if (range != 1)
        return gb_ue(b);
    unsigned int v = (unsigned int)b->data[b->pos >> 3] >> (7 - (b->pos & 7));
    b->pos++;
    v &= 1;
    return !v;
}

unsigned int gb_me(gb_bits *b, int inter, int chroma)
{
    unsigned int k = gb_ue(b);
    if (!chroma) {
        if (k > 47)
            return 0;
        return gb_cbp_tab[inter == 0][k];
    }
    if (k > 16)
        return 0;
    return gb_cbp_tab0[inter == 0][k];
}

unsigned int gb_and3(void *p, unsigned int x)
{
    return x & 3;
}

unsigned int gb_shr2(void *p, unsigned int x)
{
    return x >> 2;
}

int gb_aligned(gb_bits *b)
{
    return (b->pos & 7) == 0;
}

static inline unsigned int gb_rd8(gb_bits *b)
{
    unsigned int i = b->pos >> 3;
    unsigned int v = ((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (8 - (b->pos & 7));
    b->pos += 8;
    return v & 255;
}

void gb_renorm(gb_parser *p)
{
    gb_ctx *c = &p->c;
    while (c->range <= 0x1ffff) {
        if ((c->value & 0x1ff) == 0x100)
            c->value += (gb_rd8(&p->bs) << 1) - 0xff;
        c->value <<= 1;
        c->range <<= 1;
    }
}

int gb_bypass(gb_parser *p)
{
    gb_ctx *c = &p->c;
    if ((c->value & 0x1ff) == 0x100)
        c->value += (gb_rd8(&p->bs) << 1) - 0xff;
    int v = c->value << 1;
    int r = c->range;
    int bit = v >= r;
    c->value = v - (r & -bit);
    return bit;
}
