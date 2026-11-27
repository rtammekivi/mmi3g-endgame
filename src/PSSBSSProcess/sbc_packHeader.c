/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

extern const unsigned char sbc_crcTable[256] __asm__("d_08390b10");

void sbc_crcNibble(struct sbc *s, unsigned char d) __asm__("FUN_0821553c");
void sbc_packHeader(struct sbc *s, unsigned char *out, unsigned short *pos) __asm__("FUN_0821843c");

void sbc_packHeader(struct sbc *s, unsigned char *out, unsigned short *pos)
{
    unsigned char *crcp;
    unsigned int ch;
    unsigned int sb;
    int half;

    half = 0;
    s->crc = 0x0f;
    out[(*pos)++] = 0x9c;
    out[*pos] = s->freq << 6;
    switch (s->blocks) {
    case 8:
        out[*pos] |= 0x10;
        break;
    case 12:
        out[*pos] |= 0x20;
        break;
    case 16:
        out[*pos] |= 0x30;
        break;
    }
    out[*pos] |= s->mode << 2;
    out[*pos] |= s->alloc << 1;
    if (s->subbands == 8)
        out[*pos] |= 1;
    s->crc = sbc_crcTable[s->crc ^ out[(*pos)++]];
    out[*pos] = s->bitpool;
    s->crc = sbc_crcTable[s->crc ^ out[(*pos)++]];
    crcp = &out[*pos];
    (*pos)++;
    s->bitcount = *pos * 8;
    if (s->mode == 3) {
        out[*pos] = 0;
        for (sb = 0; sb < s->subbands; sb++)
            if (s->join[sb])
                out[*pos] |= 1 << (7 - sb);
        if (s->subbands == 8) {
            s->crc = sbc_crcTable[s->crc ^ out[(*pos)++]];
            s->bitcount += 8;
        } else {
            half = 1;
            s->bitcount += 4;
        }
    }
    for (ch = 0; ch < s->channels; ch++) {
        for (sb = 0; sb < s->subbands; sb++) {
            if (half) {
                half = 0;
                out[*pos] |= s->sf[ch][sb];
                s->crc = sbc_crcTable[s->crc ^ out[(*pos)++]];
            } else {
                out[*pos] = s->sf[ch][sb] << 4;
                if (ch == s->channels - 1 && sb == s->subbands - 1) {
                    sbc_crcNibble(s, out[*pos]);
                    out[*pos] &= 0xf0;
                }
                half = 1;
            }
            s->bitcount += 4;
        }
    }
    *crcp = s->crc;
}
