/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ga_bits {
    unsigned char *data;
    int x4;
    unsigned int pos;
};

void ga_skip(ga_bits *b, int n) __asm__("FUN_081dab00");
unsigned int ga_peek3(ga_bits *b) __asm__("FUN_081dab20");
unsigned int ga_peek6(ga_bits *b) __asm__("FUN_081dab60");
unsigned int ga_peek7(ga_bits *b) __asm__("FUN_081daba0");
unsigned int ga_peek8(ga_bits *b) __asm__("FUN_081dabe0");
unsigned int ga_peek9(ga_bits *b) __asm__("FUN_081dac20");
unsigned int ga_peek10(ga_bits *b) __asm__("FUN_081dac60");

void ga_skip(ga_bits *b, int n)
{
    b->pos += n;
}

unsigned int ga_peek3(ga_bits *b)
{
    unsigned int i = b->pos >> 3;
    return (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (13 - (b->pos & 7))) & 7;
}

unsigned int ga_peek6(ga_bits *b)
{
    unsigned int i = b->pos >> 3;
    return (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (10 - (b->pos & 7))) & 63;
}

unsigned int ga_peek7(ga_bits *b)
{
    unsigned int i = b->pos >> 3;
    return (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (9 - (b->pos & 7))) & 127;
}

unsigned int ga_peek8(ga_bits *b)
{
    unsigned int i = b->pos >> 3;
    return (((unsigned int)b->data[i] << 8 | b->data[i + 1]) >> (8 - (b->pos & 7))) & 255;
}

unsigned int ga_peek9(ga_bits *b)
{
    unsigned int i = b->pos >> 3;
    return (((unsigned int)b->data[i] << 16 | b->data[i + 1] << 8 | b->data[i + 2]) >> (15 - (b->pos & 7))) & 0x1ff;
}

unsigned int ga_peek10(ga_bits *b)
{
    unsigned int i = b->pos >> 3;
    return (((unsigned int)b->data[i] << 16 | b->data[i + 1] << 8 | b->data[i + 2]) >> (14 - (b->pos & 7))) & 0x2ff;
}
