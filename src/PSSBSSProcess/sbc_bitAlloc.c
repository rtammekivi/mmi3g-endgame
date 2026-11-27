/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

extern const signed char sbc_offset4[4][4] __asm__("d_08390b00");
extern const signed char sbc_offset8[4][8] __asm__("d_08390ae0");

void sbc_bitAlloc(struct sbc *s, unsigned char ch) __asm__("FUN_08215598");

void sbc_bitAlloc(struct sbc *s, unsigned char ch)
{
    signed char max_bitneed = 0;
    unsigned char bitcount = 0;
    unsigned char slicecount = 0;
    signed char bitslice;
    signed char loudness;
    unsigned char *sf;
    unsigned char *bits;
    unsigned int sb;
    int n;

    if (ch == 0) {
        bits = s->bits[0];
        sf = s->sf[0];
    } else {
        bits = s->bits[1];
        sf = s->sf[1];
    }
    if (s->alloc == 1) {
        for (sb = 0; sb < s->subbands; sb++) {
            s->bitneed[0][sb] = sf[sb];
            if (s->bitneed[0][sb] > max_bitneed)
                max_bitneed = s->bitneed[0][sb];
        }
    } else {
        for (sb = 0; sb < s->subbands; sb++) {
            if (sf[sb] == 0)
                s->bitneed[0][sb] = -5;
            else {
                if (s->subbands == 4)
                    loudness = sf[sb] - sbc_offset4[s->freq][sb];
                else
                    loudness = sf[sb] - sbc_offset8[s->freq][sb];
                if (loudness > 0)
                    s->bitneed[0][sb] = loudness >> 1;
                else
                    s->bitneed[0][sb] = loudness;
            }
            if (s->bitneed[0][sb] > max_bitneed)
                max_bitneed = s->bitneed[0][sb];
        }
    }
    bitslice = max_bitneed + 1;
    do {
        bitslice--;
        bitcount += slicecount;
        slicecount = 0;
        for (sb = 0; sb < s->subbands; sb++) {
            if (s->bitneed[0][sb] > bitslice + 1 && s->bitneed[0][sb] < bitslice + 16)
                slicecount++;
            else if (s->bitneed[0][sb] == bitslice + 1)
                slicecount += 2;
        }
    } while (bitcount + slicecount < s->bitpool);
    if (bitcount + slicecount == s->bitpool) {
        bitcount += slicecount;
        bitslice--;
    }
    for (sb = 0; sb < s->subbands; sb++) {
        if (s->bitneed[0][sb] < bitslice + 2)
            bits[sb] = 0;
        else {
            n = s->bitneed[0][sb] - bitslice;
            if (n > 16)
                n = 16;
            bits[sb] = n;
        }
    }
    sb = 0;
    while (bitcount < s->bitpool && sb < s->subbands) {
        if (bits[sb] >= 2 && bits[sb] < 16) {
            bits[sb]++;
            bitcount++;
        } else if (s->bitneed[0][sb] == bitslice + 1 && s->bitpool > bitcount + 1) {
            bits[sb] = 2;
            bitcount += 2;
        }
        sb++;
    }
    sb = 0;
    while (bitcount < s->bitpool && sb < s->subbands) {
        if (bits[sb] < 16) {
            bits[sb]++;
            bitcount++;
        }
        sb++;
    }
}
