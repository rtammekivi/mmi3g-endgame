/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void pred8_vertical(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_08287460");
void pred8_horizontal(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_082874a0");
void pred8_dc128(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_082874e0");
void pred8_dc_left(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_08287500");
void pred8_dc_top(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_08287540");
void pred8_dc(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_08287580");

void pred8_vertical(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, v;
    for (x = 0; x < 8; x++) {
        v = e[9 + x];
        for (y = 0; y < 8; y++)
            d[y][x] = v;
    }
}

void pred8_horizontal(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, v;
    for (y = 0; y < 8; y++) {
        v = e[7 - y];
        for (x = 0; x < 8; x++)
            d[y][x] = v;
    }
}

void pred8_dc128(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, v = 128;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++)
            d[y][x] = v;
    }
}

void pred8_dc_left(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, s = 0;
    for (y = 0; y < 8; y++)
        s += e[7 - y];
    s = (s + 4) >> 3;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++)
            d[y][x] = s;
    }
}

void pred8_dc_top(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, s = 0;
    for (x = 0; x < 8; x++)
        s += e[9 + x];
    s = (s + 4) >> 3;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++)
            d[y][x] = s;
    }
}

void pred8_dc(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, s = 0;
    for (y = 0; y < 8; y++)
        s += e[7 - y];
    for (x = 0; x < 8; x++)
        s += e[9 + x];
    s = (s + 8) >> 4;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++)
            d[y][x] = s;
    }
}
