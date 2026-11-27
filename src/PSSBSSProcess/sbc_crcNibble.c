/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct sbc_cfg {
    unsigned char bitpool;
    unsigned char freq;
    unsigned char mode;
    unsigned char alloc;
    unsigned char blocks;
    unsigned char subbands;
    unsigned char channels;
    unsigned char f7[4];
    unsigned char crc;
};

void sbc_crcNibble(struct sbc_cfg *s, unsigned char d) __asm__("FUN_0821553c");

void sbc_crcNibble(struct sbc_cfg *s, unsigned char d)
{
    unsigned char crc = s->crc;
    unsigned char shift = 7;
    unsigned char bit;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        bit = ((d >> shift--) & 1) ^ (crc >> 7);
        if (bit)
            crc = ((crc << 1) | bit) ^ 0x1c;
        else
            crc <<= 1;
    }
    s->crc = crc;
}
