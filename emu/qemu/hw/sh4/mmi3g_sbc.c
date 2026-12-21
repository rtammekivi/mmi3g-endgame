/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "hw/sh4/mmi3g_sbc.h"

static const double proto8[80] = {
    0.00000000e+00, 1.56575398e-04, 3.43256425e-04, 5.54620202e-04,
    8.23919506e-04, 1.13992507e-03, 1.47640169e-03, 1.78371725e-03,
    2.01182542e-03, 2.10371989e-03, 1.99454554e-03, 1.61656283e-03,
    9.02154502e-04, -1.78805361e-04, -1.64973098e-03, -3.49717454e-03,
    5.65949473e-03, 8.02941163e-03, 1.04584443e-02, 1.27472335e-02,
    1.46525263e-02, 1.59045603e-02, 1.62208471e-02, 1.53184106e-02,
    1.29371806e-02, 8.85757540e-03, 2.92408442e-03, -4.91578024e-03,
    -1.46404076e-02, -2.61098752e-02, -3.90751381e-02, -5.31873032e-02,
    6.79989431e-02, 8.29847578e-02, 9.75753918e-02, 1.11196689e-01,
    1.23264548e-01, 1.33264415e-01, 1.40753505e-01, 1.45389847e-01,
    1.46955068e-01, 1.45389847e-01, 1.40753505e-01, 1.33264415e-01,
    1.23264548e-01, 1.11196689e-01, 9.75753918e-02, 8.29847578e-02,
    -6.79989431e-02, -5.31873032e-02, -3.90751381e-02, -2.61098752e-02,
    -1.46404076e-02, -4.91578024e-03, 2.92408442e-03, 8.85757540e-03,
    1.29371806e-02, 1.53184106e-02, 1.62208471e-02, 1.59045603e-02,
    1.46525263e-02, 1.27472335e-02, 1.04584443e-02, 8.02941163e-03,
    -5.65949473e-03, -3.49717454e-03, -1.64973098e-03, -1.78805361e-04,
    9.02154502e-04, 1.61656283e-03, 1.99454554e-03, 2.10371989e-03,
    2.01182542e-03, 1.78371725e-03, 1.47640169e-03, 1.13992507e-03,
    8.23919506e-04, 5.54620202e-04, 3.43256425e-04, 1.56575398e-04,
};

static const double proto4[40] = {
    0.00000000e+00, 5.36548976e-04, 1.49188357e-03, 2.73370904e-03,
    3.83720193e-03, 3.89205149e-03, 1.86581691e-03, -3.06012286e-03,
    1.09137620e-02, 2.04385087e-02, 2.88757392e-02, 3.21939290e-02,
    2.58767811e-02, 6.13245186e-03, -2.88217274e-02, -7.76463494e-02,
    1.35593274e-01, 1.94987841e-01, 2.46636662e-01, 2.81828203e-01,
    2.94315332e-01, 2.81828203e-01, 2.46636662e-01, 1.94987841e-01,
    -1.35593274e-01, -7.76463494e-02, -2.88217274e-02, 6.13245186e-03,
    2.58767811e-02, 3.21939290e-02, 2.88757392e-02, 2.04385087e-02,
    -1.09137620e-02, -3.06012286e-03, 1.86581691e-03, 3.89205149e-03,
    3.83720193e-03, 2.73370904e-03, 1.49188357e-03, 5.36548976e-04,
};

static const int8_t offset4[4][4] = {
    { -1, 0, 0, 0 }, { -2, 0, 0, 1 }, { -2, 0, 0, 1 }, { -2, 0, 0, 1 },
};

static const int8_t offset8[4][8] = {
    { -2, 0, 0, 0, 0, 0, 0, 1 }, { -3, 0, 0, 0, 0, 0, 1, 2 },
    { -4, 0, 0, 0, 0, 0, 1, 2 }, { -4, 0, 0, 0, 0, 0, 1, 2 },
};

static const int rates[4] = { 16000, 32000, 44100, 48000 };

enum { MONO, DUAL, STEREO, JOINT };

typedef struct {
    const uint8_t *p;
    unsigned len, bit;
} Bits;

static unsigned get(Bits *b, unsigned n)
{
    unsigned v = 0;

    while (n--) {
        unsigned byte = b->bit >> 3;

        v <<= 1;
        if (byte < b->len) {
            v |= (b->p[byte] >> (7 - (b->bit & 7))) & 1;
        }
        b->bit++;
    }
    return v;
}

static uint8_t crc8(const uint8_t *p, unsigned bits)
{
    uint8_t crc = 0x0f;

    for (unsigned i = 0; i < bits; i++) {
        unsigned in = (p[i >> 3] >> (7 - (i & 7))) & 1;
        unsigned top = crc >> 7;

        crc <<= 1;
        if (top ^ in) {
            crc ^= 0x1d;
        }
    }
    return crc;
}

static void bit_alloc(int alloc, int fs, int nsb, int nch, int mode,
                      int bitpool, const uint8_t sf[2][8], int bits[2][8])
{
    int need[2][8];
    int chs = mode == MONO || mode == DUAL ? nch : 1;

    for (int pass = 0; pass < chs; pass++) {
        int c0 = mode == MONO || mode == DUAL ? pass : 0;
        int c1 = mode == MONO || mode == DUAL ? pass : 1;
        int maxneed = 0, bitcount = 0, slicecount = 0, slice;

        for (int ch = c0; ch <= c1; ch++) {
            for (int sb = 0; sb < nsb; sb++) {
                int n;

                if (alloc) {
                    n = sf[ch][sb];
                } else if (sf[ch][sb] == 0) {
                    n = -5;
                } else {
                    int off = nsb == 4 ? offset4[fs][sb] : offset8[fs][sb];
                    int loud = sf[ch][sb] - off;

                    n = loud > 0 ? loud / 2 : loud;
                }
                need[ch][sb] = n;
                maxneed = MAX(maxneed, n);
            }
        }
        slice = maxneed + 1;
        do {
            slice--;
            bitcount += slicecount;
            slicecount = 0;
            for (int ch = c0; ch <= c1; ch++) {
                for (int sb = 0; sb < nsb; sb++) {
                    if (need[ch][sb] > slice + 1 && need[ch][sb] < slice + 16) {
                        slicecount++;
                    } else if (need[ch][sb] == slice + 1) {
                        slicecount += 2;
                    }
                }
            }
        } while (bitcount + slicecount < bitpool);
        if (bitcount + slicecount == bitpool) {
            bitcount += slicecount;
            slice--;
        }
        for (int ch = c0; ch <= c1; ch++) {
            for (int sb = 0; sb < nsb; sb++) {
                bits[ch][sb] = need[ch][sb] < slice + 2 ? 0 :
                               MIN(need[ch][sb] - slice, 16);
            }
        }
        for (int sb = 0, ch = c0; bitcount < bitpool && sb < nsb;) {
            if (bits[ch][sb] >= 2 && bits[ch][sb] < 16) {
                bits[ch][sb]++;
                bitcount++;
            } else if (need[ch][sb] == slice + 1 && bitpool > bitcount + 1) {
                bits[ch][sb] = 2;
                bitcount += 2;
            }
            if (ch < c1) {
                ch++;
            } else {
                ch = c0;
                sb++;
            }
        }
        for (int sb = 0, ch = c0; bitcount < bitpool && sb < nsb;) {
            if (bits[ch][sb] < 16) {
                bits[ch][sb]++;
                bitcount++;
            }
            if (ch < c1) {
                ch++;
            } else {
                ch = c0;
                sb++;
            }
        }
    }
}

int mmi3g_sbc_frame_len(const uint8_t *p, unsigned len)
{
    int blocks, mode, nsb, nch, bitpool;

    if (len < 4 || p[0] != 0x9c) {
        return -1;
    }
    blocks = 4 * (((p[1] >> 4) & 3) + 1);
    mode = (p[1] >> 2) & 3;
    nsb = p[1] & 1 ? 8 : 4;
    nch = mode == MONO ? 1 : 2;
    bitpool = p[2];
    if (mode == MONO || mode == DUAL) {
        return 4 + (4 * nsb * nch) / 8 + (blocks * nch * bitpool + 7) / 8;
    }
    return 4 + (4 * nsb * 2) / 8 +
           ((mode == JOINT ? nsb : 0) + blocks * bitpool + 7) / 8;
}

static void synth(MMI3GSbc *s, int ch, int nsb, const double *sb,
                  int16_t *out, int stride)
{
    double *v = s->v[ch];
    double u[80];
    int n2 = 2 * nsb;
    const double *proto = nsb == 8 ? proto8 : proto4;

    double (*n)[8] = nsb == 8 ? s->n8 : s->n4;

    if (!s->have_n) {
        for (int k = 0; k < 16; k++) {
            for (int i = 0; i < 8; i++) {
                s->n8[k][i] = cos((i + 0.5) * (k + 4) * G_PI / 8);
                s->n4[k][i] = i < 4 && k < 8 ?
                              cos((i + 0.5) * (k + 2) * G_PI / 4) : 0;
            }
        }
        s->have_n = true;
    }
    memmove(v + n2, v, sizeof(double) * (20 * nsb - n2));
    for (int k = 0; k < n2; k++) {
        double acc = 0;

        for (int i = 0; i < nsb; i++) {
            acc += n[k][i] * sb[i];
        }
        v[k] = acc;
    }
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < nsb; j++) {
            u[i * n2 + j] = v[i * 4 * nsb + j];
            u[i * n2 + nsb + j] = v[i * 4 * nsb + 3 * nsb + j];
        }
    }
    for (int j = 0; j < nsb; j++) {
        double acc = 0;

        for (int i = 0; i < 10; i++) {
            int k = j + nsb * i;

            acc += u[k] * proto[k] * -nsb;
        }
        acc = acc > 32767 ? 32767 : acc < -32768 ? -32768 : acc;
        out[j * stride] = (int16_t)lrint(acc);
    }
}

int mmi3g_sbc_decode(MMI3GSbc *s, const uint8_t *p, unsigned len,
                     int16_t *pcm, int *rate, int *frames)
{
    Bits b = { .p = p, .len = len, .bit = 0 };
    int fs, blocks, mode, alloc, nsb, nch, bitpool, flen;
    uint8_t sf[2][8] = { { 0 } }, join = 0;
    int bits[2][8] = { { 0 } };
    uint8_t crcbuf[11] = { 0 };
    unsigned crcbits;
    double sb[2][8];

    flen = mmi3g_sbc_frame_len(p, len);
    if (flen < 0 || (unsigned)flen > len) {
        return -1;
    }
    get(&b, 8);
    fs = get(&b, 2);
    blocks = 4 * (get(&b, 2) + 1);
    mode = get(&b, 2);
    alloc = get(&b, 1);
    nsb = get(&b, 1) ? 8 : 4;
    bitpool = get(&b, 8);
    get(&b, 8);
    nch = mode == MONO ? 1 : 2;
    if (mode == JOINT) {
        join = get(&b, nsb);
    }
    for (int ch = 0; ch < nch; ch++) {
        for (int i = 0; i < nsb; i++) {
            sf[ch][i] = get(&b, 4);
        }
    }
    crcbits = b.bit - 32 + 16;
    crcbuf[0] = p[1];
    crcbuf[1] = p[2];
    for (unsigned i = 32; i < b.bit; i += 8) {
        crcbuf[2 + (i - 32) / 8] = p[i / 8];
    }
    if (crc8(crcbuf, crcbits) != p[3]) {
        s->crc_errors++;
        return -1;
    }
    bit_alloc(alloc, fs, nsb, nch, mode, bitpool, sf, bits);
    for (int blk = 0; blk < blocks; blk++) {
        for (int ch = 0; ch < nch; ch++) {
            for (int i = 0; i < nsb; i++) {
                int nb = bits[ch][i];

                if (nb) {
                    double levels = (1 << nb) - 1;
                    unsigned q = get(&b, nb);

                    sb[ch][i] = (double)(2 << sf[ch][i]) *
                                ((2.0 * q + 1.0) / levels - 1.0);
                } else {
                    sb[ch][i] = 0;
                }
            }
        }
        if (mode == JOINT) {
            for (int i = 0; i < nsb; i++) {
                if (join & (1 << (nsb - 1 - i))) {
                    double l = sb[0][i] + sb[1][i];

                    sb[1][i] = sb[0][i] - sb[1][i];
                    sb[0][i] = l;
                }
            }
        }
        for (int ch = 0; ch < 2; ch++) {
            synth(s, ch, nsb, sb[nch == 1 ? 0 : ch], pcm + blk * nsb * 2 + ch,
                  2);
        }
    }
    *rate = rates[fs];
    *frames = blocks * nsb;
    return flen;
}

void mmi3g_sbc_reset(MMI3GSbc *s)
{
    memset(s->v, 0, sizeof(s->v));
}
