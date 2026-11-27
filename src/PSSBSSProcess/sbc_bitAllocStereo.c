/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

extern const signed char sbc_offset4[4][4] __asm__("d_08390b00");
extern const signed char sbc_offset8[4][8] __asm__("d_08390ae0");

void sbc_bitAllocStereo(struct sbc *s) __asm__("FUN_082157dc");

void sbc_bitAllocStereo(struct sbc *s)
{
    signed char max_bitneed = 0;
    unsigned char bitcount = 0;
    unsigned char slicecount = 0;
    signed char bitslice;
    signed char loudness;
    unsigned int sb;
    int n;

    if (s->alloc == 1) {
        for (sb = 0; sb < s->subbands; sb++) {
            s->bitneed[0][sb] = s->sf[0][sb];
            if (s->bitneed[0][sb] > max_bitneed)
                max_bitneed = s->bitneed[0][sb];
        }
        for (sb = 0; sb < s->subbands; sb++) {
            s->bitneed[1][sb] = s->sf[1][sb];
            if (s->bitneed[1][sb] > max_bitneed)
                max_bitneed = s->bitneed[1][sb];
        }
    } else {
        for (sb = 0; sb < s->subbands; sb++) {
            if (s->sf[0][sb] == 0)
                s->bitneed[0][sb] = -5;
            else {
                if (s->subbands == 4)
                    loudness = s->sf[0][sb] - sbc_offset4[s->freq][sb];
                else
                    loudness = s->sf[0][sb] - sbc_offset8[s->freq][sb];
                if (loudness > 0)
                    s->bitneed[0][sb] = loudness >> 1;
                else
                    s->bitneed[0][sb] = loudness;
            }
            if (s->bitneed[0][sb] > max_bitneed)
                max_bitneed = s->bitneed[0][sb];
        }
        for (sb = 0; sb < s->subbands; sb++) {
            if (s->sf[1][sb] == 0)
                s->bitneed[1][sb] = -5;
            else {
                if (s->subbands == 4)
                    loudness = s->sf[1][sb] - sbc_offset4[s->freq][sb];
                else
                    loudness = s->sf[1][sb] - sbc_offset8[s->freq][sb];
                if (loudness > 0)
                    s->bitneed[1][sb] = loudness >> 1;
                else
                    s->bitneed[1][sb] = loudness;
            }
            if (s->bitneed[1][sb] > max_bitneed)
                max_bitneed = s->bitneed[1][sb];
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
        for (sb = 0; sb < s->subbands; sb++) {
            if (s->bitneed[1][sb] > bitslice + 1 && s->bitneed[1][sb] < bitslice + 16)
                slicecount++;
            else if (s->bitneed[1][sb] == bitslice + 1)
                slicecount += 2;
        }
    } while (bitcount + slicecount < s->bitpool);
    if (bitcount + slicecount == s->bitpool) {
        bitcount += slicecount;
        bitslice--;
    }
    for (sb = 0; sb < s->subbands; sb++) {
        if (s->bitneed[0][sb] < bitslice + 2)
            s->bits[0][sb] = 0;
        else {
            n = s->bitneed[0][sb] - bitslice;
            s->bits[0][sb] = n > 16 ? 16 : n;
        }
    }
    for (sb = 0; sb < s->subbands; sb++) {
        if (s->bitneed[1][sb] < bitslice + 2)
            s->bits[1][sb] = 0;
        else {
            n = s->bitneed[1][sb] - bitslice;
            s->bits[1][sb] = n > 16 ? 16 : n;
        }
    }
    sb = 0;
    while (bitcount < s->bitpool && sb < s->subbands) {
        if (s->bits[0][sb] >= 2 && s->bits[0][sb] < 16) {
            s->bits[0][sb]++;
            bitcount++;
        } else if (s->bitneed[0][sb] == bitslice + 1 && s->bitpool > bitcount + 1) {
            s->bits[0][sb] = 2;
            bitcount += 2;
        }
        if (!(bitcount < s->bitpool && sb < s->subbands))
            break;
        if (s->bits[1][sb] >= 2 && s->bits[1][sb] < 16) {
            s->bits[1][sb]++;
            bitcount++;
        } else if (s->bitneed[1][sb] == bitslice + 1 && s->bitpool > bitcount + 1) {
            s->bits[1][sb] = 2;
            bitcount += 2;
        }
        sb++;
    }
    sb = 0;
    while (bitcount < s->bitpool && sb < s->subbands) {
        if (s->bits[0][sb] < 16) {
            s->bits[0][sb]++;
            bitcount++;
        }
        if (!(bitcount < s->bitpool && sb < s->subbands))
            break;
        if (s->bits[1][sb] < 16) {
            s->bits[1][sb]++;
            bitcount++;
        }
        sb++;
    }
}
