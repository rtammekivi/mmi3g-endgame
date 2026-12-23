static int crc_ready = 0;
static unsigned int crc_table[256];

unsigned int crc_update(unsigned int crc, const signed char *p, unsigned int n) __asm__("FUN_00011d6c");

unsigned int crc_update(unsigned int crc, const signed char *p, unsigned int n)
{
    unsigned int i;
    unsigned int j;
    unsigned int c;

    if (crc_ready == 0) {
        for (i = 0; i <= 255; i++) {
            unsigned int k;
            unsigned int e = i;

            for (k = 0; k <= 7; k++) {
                if (e & 1)
                    e = (e >> 1) ^ 0xedb88320;
                else
                    e >>= 1;
            }
            crc_table[i] = e;
        }
        crc_ready = 1;
    }
    c = ~crc;
    for (j = 0; j < n; j++)
        c = crc_table[(c ^ p[j]) & 0xff] ^ (c >> 8);
    c = ~c;
    return c;
}
