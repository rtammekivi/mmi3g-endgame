/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void pred8_diag_down_left(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_082875e0");
void pred8_diag_down_right(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_08287680");
void pred8_vertical_right(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_082876c0");
void pred8_horizontal_down(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_082877c0");
void pred8_vertical_left(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_08287880");
void pred8_horizontal_up(void *c, const unsigned char *e, unsigned char (*d)[8]) __asm__("FUN_08287920");

void pred8_diag_down_left(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            if (x == 7 && y == 7)
                d[y][x] = (e[23] + 3 * e[24] + 2) >> 2;
            else
                d[y][x] = (e[x + y + 9] + 2 * e[x + y + 10] + e[x + y + 11] + 2) >> 2;
}

void pred8_diag_down_right(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            d[y][x] = (e[x - y + 7] + 2 * e[x - y + 8] + e[x - y + 9] + 2) >> 2;
}

void pred8_vertical_right(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, z;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            z = 2 * x - y;
            if (z >= 0) {
                if ((z & 1) == 0)
                    d[y][x] = (e[x - (y >> 1) + 8] + e[x - (y >> 1) + 9] + 1) >> 1;
                else
                    d[y][x] = (e[x - (y >> 1) + 7] + 2 * e[x - (y >> 1) + 8] + e[x - (y >> 1) + 9] + 2) >> 2;
            } else
                d[y][x] = (e[z + 8] + 2 * e[z + 9] + e[z + 10] + 2) >> 2;
        }
}

void pred8_horizontal_down(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, z;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            z = 2 * y - x;
            if (z >= 0) {
                if ((z & 1) == 0)
                    d[y][x] = (e[(x >> 1) - y + 8] + e[(x >> 1) - y + 7] + 1) >> 1;
                else
                    d[y][x] = (e[(x >> 1) - y + 9] + 2 * e[(x >> 1) - y + 8] + e[(x >> 1) - y + 7] + 2) >> 2;
            } else
                d[y][x] = (e[8 - z] + 2 * e[7 - z] + e[6 - z] + 2) >> 2;
        }
}

void pred8_vertical_left(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            if ((y & 1) == 0)
                d[y][x] = (e[x + (y >> 1) + 9] + e[x + (y >> 1) + 10] + 1) >> 1;
            else
                d[y][x] = (e[x + (y >> 1) + 9] + 2 * e[x + (y >> 1) + 10] + e[x + (y >> 1) + 11] + 2) >> 2;
}

void pred8_horizontal_up(void *c, const unsigned char *e, unsigned char (*d)[8])
{
    int x, y, z;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            z = x + 2 * y;
            if (z < 13) {
                if ((z & 1) == 0)
                    d[y][x] = (e[7 - y - (x >> 1)] + e[6 - y - (x >> 1)] + 1) >> 1;
                else
                    d[y][x] = (e[7 - y - (x >> 1)] + 2 * e[6 - y - (x >> 1)] + e[5 - y - (x >> 1)] + 2) >> 2;
            } else if (z == 13)
                d[y][x] = (e[1] + 3 * e[0] + 2) >> 2;
            else
                d[y][x] = e[0];
        }
}
