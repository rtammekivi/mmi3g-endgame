/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

void sbc_packSamples(struct sbc *s, unsigned char *out, unsigned short *pos) __asm__("FUN_082186f0");

static void sbc_putBits(unsigned short v, struct sbc *s, unsigned short *pos, unsigned char bits, unsigned char *out)
{
    unsigned char n;
    int r;
    unsigned char *p;

    do {
        r = s->bitcount & 7;
        n = 8 - r;
        p = &out[*pos];
        if (n == 8)
            *p = 0;
        if (bits > n) {
            *p |= v >> (bits - n);
            bits -= n;
            s->bitcount += n;
            out[++*pos] = 0;
        } else {
            v <<= 8 - bits;
            *p |= v >> (8 - n);
            s->bitcount += bits;
            if (bits == n)
                (*pos)++;
            bits = 0;
        }
    } while (bits);
}

void sbc_packSamples(struct sbc *s, unsigned char *out, unsigned short *pos)
{
    unsigned int blk;
    unsigned int ch;
    unsigned int sb;
    unsigned short levels;
    int x;
    unsigned short q;

    for (ch = 0; ch < s->channels; ch++)
        for (sb = 0; sb < s->subbands; sb++)
            s->levels[ch][sb] = (1 << s->bits[ch][sb]) - 1;
    if ((s->bitcount & 7) == 0)
        out[*pos] = 0;
    for (blk = 0; blk < s->blocks; blk++) {
        for (ch = 0; ch < s->channels; ch++) {
            for (sb = 0; sb < s->subbands; sb++) {
                levels = s->levels[ch][sb];
                if (levels != 0) {
                    x = ((s->sb_sample[blk][ch][sb] >> 1) << (15 - s->sf[ch][sb])) + 0x40000000;
                    x = (((short)(x >> 16) * levels) * 2 + (((x & 0xffff) * levels) >> 15)) >> 1;
                    if (x < 0)
                        q = (int)(x < 0xc0000000 ? 0xc0000000 : x) >> 15;
                    else
                        q = (x > 0x3fff8000 ? 0x3fff8000 : x) >> 15;
                    sbc_putBits(q, s, pos, s->bits[ch][sb], out);
                }
            }
        }
    }
    if (s->bitcount & 7)
        (*pos)++;
}
