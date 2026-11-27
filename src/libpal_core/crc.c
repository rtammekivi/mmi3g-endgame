#include "pal.h"

static int crcTableInit = 0;
static unsigned int crcTable[256];

unsigned int StarRec_Crc32Update(unsigned int crc, const void *data, unsigned int size)
{
    const unsigned char *buf = data;
    unsigned int i, j, k, c, r;

    if (crcTableInit == 0) {
        for (k = 0; k < 256; k++) {
            c = k;
            for (j = 0; j < 8; j++) {
                if (c & 1)
                    c = (c >> 1) ^ 0xedb88320;
                else
                    c >>= 1;
            }
            crcTable[k] = c;
        }
        crcTableInit = 1;
    }
    r = ~crc;
    for (i = 0; i < size; i++)
        r = crcTable[(r ^ buf[i]) & 0xff] ^ (r >> 8);
    r = ~r;
    return r;
}

unsigned int StarRec_Crc32Calc(const void *data, unsigned int size)
{
    return StarRec_Crc32Update(0, data, size);
}
