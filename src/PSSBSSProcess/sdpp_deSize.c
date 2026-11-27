/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int sdpp_deSize(const unsigned char *buf, int *pos) __asm__("FUN_08210b38");

unsigned int sdpp_deSize(const unsigned char *buf, int *pos)
{
    unsigned int n = 0;
    int i;

    switch (buf[*pos] & 7) {
    case 0:
        n = 1;
        (*pos)++;
        break;
    case 1:
        n = 2;
        (*pos)++;
        break;
    case 2:
        n = 4;
        (*pos)++;
        break;
    case 3:
        n = 8;
        (*pos)++;
        break;
    case 4:
        n = 16;
        (*pos)++;
        break;
    case 5:
        n = buf[*pos + 1];
        *pos += 2;
        break;
    case 6:
        i = *pos;
        n = buf[i + 1] << 8 | buf[i + 2];
        *pos = i + 3;
        break;
    case 7:
        i = *pos;
        n = buf[i + 1] << 24 | buf[i + 2] << 16 | buf[i + 3] << 8 | buf[i + 4];
        *pos = i + 5;
        break;
    }
    return n;
}
