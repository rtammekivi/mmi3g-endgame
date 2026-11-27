/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

extern const int sbc_ana4[8][4] __asm__("d_083907e0");
extern const int sbc_ana8[16][8] __asm__("d_083905e0");

unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
int sbc_cfgValid(struct sbc_enc *s) __asm__("FUN_08215408");
unsigned short sbc_frameLen(struct sbc_enc *s) __asm__("FUN_0821546c");
void sbc_bitAlloc(struct sbc_enc *s, unsigned char ch) __asm__("FUN_08215598");
void sbc_bitAllocStereo(struct sbc_enc *s) __asm__("FUN_082157dc");
void sbc_packHeader(struct sbc_enc *s, unsigned char *out, unsigned short *pos) __asm__("FUN_0821843c");
void sbc_packSamples(struct sbc_enc *s, unsigned char *out, unsigned short *pos) __asm__("FUN_082186f0");
int sbc_encode(struct sbc_enc *s, struct sbc_buf *pcm, unsigned short *frames, unsigned char *out, unsigned short *len,
               unsigned short cap) __asm__("FUN_0821893c");

static inline __attribute__((always_inline)) int sbc_hi(int v)
{
    return v >> 15;
}

static inline __attribute__((always_inline)) int sbc_lo(int v)
{
    return v & 0x7fff;
}

static inline __attribute__((always_inline)) int sbc_mul(int x, int c)
{
    int a = x;
    int b = c;
    int r;

    r = a * sbc_hi(b);
    r += (a * sbc_lo(b)) >> 15;
    return r;
}

#define sbc_mul32(a, b) ((((a) >> 15) * ((b) >> 15)) + ((((a) >> 15) * ((b) & 0x7fff)) >> 15) + ((((a) & 0x7fff) * ((b) >> 15)) >> 15))

static inline __attribute__((always_inline)) void sbc_window4(struct sbc_enc *s, short *x)
{
    s->t[0] = sbc_mul(x[8] - x[32], 0xb2cfa1) + sbc_mul(x[16] - x[24], 0x8ad8f68);
    s->t[1] = sbc_mul(x[1], 0x8ca72) + sbc_mul(x[9], 0x14edd50) + sbc_mul(x[17], 0xc7aae47) + sbc_mul(x[25], -0x4f82863) + sbc_mul(x[33], -0x322314);
    s->t[2] = sbc_mul(x[2], 0x187168) + sbc_mul(x[10], 0x1d9199f) + sbc_mul(x[18], 0xfc8e522) + sbc_mul(x[26], -0x1d83715) + sbc_mul(x[34], 0x1e91cc);
    s->t[3] = sbc_mul(x[3], 0x2cca00) + sbc_mul(x[11], 0x20f771f) + sbc_mul(x[19], 0x12097927) + sbc_mul(x[27], 0x64795d) + sbc_mul(x[35], 0x3fc471);
    s->t[4] = sbc_mul(x[4] + x[36], 0x3ede63) + sbc_mul(x[12] + x[28], 0x1a7f715) + sbc_mul(x[20], 0x12d60ff8);
    s->t[5] = sbc_mul(x[5], 0x3fc471) + sbc_mul(x[13], 0x64795d) + sbc_mul(x[21], 0x12097927) + sbc_mul(x[29], 0x20f771f) + sbc_mul(x[37], 0x2cca00);
    s->t[6] = sbc_mul(x[6], 0x1e91cc) + sbc_mul(x[14] - x[30], -0x1d83715) + sbc_mul(x[22], 0xfc8e522) + sbc_mul(x[38], 0x187168);
    s->t[7] = sbc_mul(x[7], -0x322314) + sbc_mul(x[15], -0x4f82863) + sbc_mul(x[23], 0xc7aae47) + sbc_mul(x[31], 0x14edd50) + sbc_mul(x[39], 0x8ca72);
}

static inline __attribute__((always_inline)) void sbc_window8(struct sbc_enc *s, short *x)
{
    int *t = s->t;

    *t = sbc_mul(x[16] - x[64], 0x5cb9a3) + sbc_mul(x[32] - x[48], 0x45a183c);
    s->t[1] = sbc_mul(x[1], 0x290b8) + sbc_mul(x[17], 0x838dca) + sbc_mul(x[33], 0x54f9f4c) + sbc_mul(x[49], -0x3676bb6) + sbc_mul(x[65], -0x394c35);
    s->t[2] = sbc_mul(x[2], 0x59fb7) + sbc_mul(x[18], 0xab59e4) + sbc_mul(x[34], 0x63eacda) + sbc_mul(x[50], -0x2803501) + sbc_mul(x[66], -0x1b0778);
    s->t[3] = sbc_mul(x[3], 0x9163d) + sbc_mul(x[19], 0xd0d9c4) + sbc_mul(x[35], 0x71dd8b6) + sbc_mul(x[51], -0x1abc8c0) + sbc_mul(x[67], -0x2edf5);
    s->t[4] = sbc_mul(x[4], 0xd7fc3) + sbc_mul(x[20], 0xf01125) + sbc_mul(x[36], 0x7e390fb) + sbc_mul(x[52], -0xefde50) + sbc_mul(x[68], 0xec7e8);
    s->t[5] = sbc_mul(x[5], 0x12ad30) + sbc_mul(x[21], 0x104948e) + sbc_mul(x[37], 0x8876777) + sbc_mul(x[53], -0x508a45) + sbc_mul(x[69], 0x1a7c5a);
    s->t[6] = sbc_mul(x[6], 0x183079) + sbc_mul(x[22], 0x109c328) + sbc_mul(x[38], 0x9021afc) + sbc_mul(x[54], 0x2fe87e) + sbc_mul(x[70], 0x20adb9);
    s->t[7] = sbc_mul(x[7], 0x1d3972) + sbc_mul(x[23], 0xfafa11) + sbc_mul(x[39], 0x94e1136) + sbc_mul(x[55], 0x911f5c) + sbc_mul(x[71], 0x2277a3);
    s->t[8] = sbc_mul(x[8] + x[72], 0x20f634) + sbc_mul(x[24] + x[56], 0xd3f676) + sbc_mul(x[40], 0x967b639);
    s->t[9] = sbc_mul(x[9], 0x2277a3) + sbc_mul(x[25], 0x911f5c) + sbc_mul(x[41], 0x94e1136) + sbc_mul(x[57], 0xfafa11) + sbc_mul(x[73], 0x1d3972);
    s->t[10] = sbc_mul(x[10], 0x20adb9) + sbc_mul(x[26], 0x2fe87e) + sbc_mul(x[42], 0x9021afc) + sbc_mul(x[58], 0x109c328) + sbc_mul(x[74], 0x183079);
    s->t[11] = sbc_mul(x[11], 0x1a7c5a) + sbc_mul(x[27], -0x508a45) + sbc_mul(x[43], 0x8876777) + sbc_mul(x[59], 0x104948e) + sbc_mul(x[75], 0x12ad30);
    s->t[12] = sbc_mul(x[12], 0xec7e8) + sbc_mul(x[28], -0xefde50) + sbc_mul(x[44], 0x7e390fb) + sbc_mul(x[60], 0xf01125) + sbc_mul(x[76], 0xd7fc3);
    s->t[13] = sbc_mul(x[13], -0x2edf5) + sbc_mul(x[29], -0x1abc8c0) + sbc_mul(x[45], 0x71dd8b6) + sbc_mul(x[61], 0xd0d9c4) + sbc_mul(x[77], 0x9163d);
    s->t[14] = sbc_mul(x[14], -0x1b0778) + sbc_mul(x[30], -0x2803501) + sbc_mul(x[46], 0x63eacda) + sbc_mul(x[62], 0xab59e4) + sbc_mul(x[78], 0x59fb7);
    s->t[15] = sbc_mul(x[15], -0x394c35) + sbc_mul(x[31], -0x3676bb6) + sbc_mul(x[47], 0x54f9f4c) + sbc_mul(x[63], 0x838dca) + sbc_mul(x[79], 0x290b8);
}

static inline __attribute__((always_inline)) void sbc_analyze4(struct sbc_enc *s, struct sbc_buf *in)
{
    unsigned int blk;
    unsigned short off;
    unsigned char *p;
    short *x;
    unsigned int i;
    int *out;

    off = 0;
    for (blk = 0; blk < s->blocks; blk++) {
        p = in->data + off;
        if (s->pos[0] == 0) {
            for (i = 0; i < 36; i++)
                s->X[0][124 + i] = s->X[0][4 + i];
            s->pos[0] = 120;
        }
        x = &s->X[0][s->pos[0]];
        s->pos[0] -= 4;
        if (s->channels == 1) {
            for (i = 4; i > 0; i--) {
                x[i - 1] = le16_get(p);
                p += 2;
            }
        } else {
            for (i = 4; i > 0; i--) {
                x[i - 1] = le16_get(p);
                p += 4;
            }
        }
        sbc_window4(s, x);
        for (i = 0; i < 4; i++) {
            out = &s->sb_sample[blk][0][i];
            *out = sbc_mul32(s->t[0] + s->t[4], sbc_ana4[0][i]);
            *out += sbc_mul32(s->t[1] + s->t[3], sbc_ana4[1][i]);
            *out += s->t[2];
            *out += sbc_mul32(s->t[5] - s->t[7], sbc_ana4[5][i]);
        }
        if (s->channels > 1) {
            p = in->data + off + 2;
            if (s->pos[1] == 0) {
                for (i = 0; i < 36; i++)
                    s->X[1][124 + i] = s->X[1][4 + i];
                s->pos[1] = 120;
            }
            x = &s->X[1][s->pos[1]];
            s->pos[1] -= 4;
            if (s->channels == 1) {
                for (i = 4; i > 0; i--) {
                    x[i - 1] = le16_get(p);
                    p += 2;
                }
            } else {
                for (i = 4; i > 0; i--) {
                    x[i - 1] = le16_get(p);
                    p += 4;
                }
            }
            sbc_window4(s, x);
            for (i = 0; i < 4; i++) {
                out = &s->sb_sample[blk][1][i];
                *out = sbc_mul32(s->t[0] + s->t[4], sbc_ana4[0][i]);
                *out += sbc_mul32(s->t[1] + s->t[3], sbc_ana4[1][i]);
                *out += s->t[2];
                *out += sbc_mul32(s->t[5] - s->t[7], sbc_ana4[5][i]);
            }
            off += 16;
        } else
            off += 8;
    }
}

static inline __attribute__((always_inline)) void sbc_analyze8(struct sbc_enc *s, struct sbc_buf *in)
{
    unsigned int blk;
    unsigned short off;
    unsigned char *p;
    short *x;
    unsigned int i;
    int *out;

    off = 0;
    for (blk = 0; blk < s->blocks; blk++) {
        p = in->data + off;
        if (s->pos[0] == 0) {
            for (i = 0; i < 72; i++)
                s->X[0][88 + i] = s->X[0][8 + i];
            s->pos[0] = 80;
        }
        x = &s->X[0][s->pos[0]];
        s->pos[0] -= 8;
        if (s->channels == 1) {
            for (i = 8; i > 0; i--) {
                x[i - 1] = le16_get(p);
                p += 2;
            }
        } else {
            for (i = 8; i > 0; i--) {
                x[i - 1] = le16_get(p);
                p += 4;
            }
        }
        sbc_window8(s, x);
        for (i = 0; i < 8; i++) {
            out = &s->sb_sample[blk][0][i];
            *out = sbc_mul32(s->t[0] + s->t[8], sbc_ana8[0][i]);
            *out += sbc_mul32(s->t[1] + s->t[7], sbc_ana8[1][i]);
            *out += sbc_mul32(s->t[2] + s->t[6], sbc_ana8[2][i]);
            *out += sbc_mul32(s->t[3] + s->t[5], sbc_ana8[3][i]);
            *out += s->t[4];
            *out += sbc_mul32(s->t[9] - s->t[15], sbc_ana8[9][i]);
            *out += sbc_mul32(s->t[10] - s->t[14], sbc_ana8[10][i]);
            *out += sbc_mul32(s->t[11] - s->t[13], sbc_ana8[11][i]);
        }
        if (s->channels > 1) {
            p = in->data + off + 2;
            if (s->pos[1] == 0) {
                for (i = 0; i < 72; i++)
                    s->X[1][88 + i] = s->X[1][8 + i];
                s->pos[1] = 80;
            }
            x = &s->X[1][s->pos[1]];
            s->pos[1] -= 8;
            if (s->channels == 1) {
                for (i = 8; i > 0; i--) {
                    x[i - 1] = le16_get(p);
                    p += 2;
                }
            } else {
                for (i = 8; i > 0; i--) {
                    x[i - 1] = le16_get(p);
                    p += 4;
                }
            }
            sbc_window8(s, x);
            for (i = 0; i < 8; i++) {
                out = &s->sb_sample[blk][1][i];
                *out = sbc_mul32(s->t[0] + s->t[8], sbc_ana8[0][i]);
                *out += sbc_mul32(s->t[1] + s->t[7], sbc_ana8[1][i]);
                *out += sbc_mul32(s->t[2] + s->t[6], sbc_ana8[2][i]);
                *out += sbc_mul32(s->t[3] + s->t[5], sbc_ana8[3][i]);
                *out += s->t[4];
                *out += sbc_mul32(s->t[9] - s->t[15], sbc_ana8[9][i]);
                *out += sbc_mul32(s->t[10] - s->t[14], sbc_ana8[10][i]);
                *out += sbc_mul32(s->t[11] - s->t[13], sbc_ana8[11][i]);
            }
            off += 32;
        } else
            off += 16;
    }
}

static inline __attribute__((always_inline)) void sbc_scale(struct sbc_enc *s)
{
    unsigned int sb;
    unsigned int blk;
    int mL;
    int mR;
    int mS;
    int mD;
    int a;

    for (sb = 0; sb < s->subbands; sb++) {
        mL = 0;
        mR = 0;
        mS = 0;
        mD = 0;
        for (blk = 0; blk < s->blocks; blk++) {
            a = (s->sb_sample[blk][0][sb] < 0 ? -s->sb_sample[blk][0][sb] : s->sb_sample[blk][0][sb]) >> 15;
            if (a > mL)
                mL = a;
            if (s->channels > 1) {
                a = (s->sb_sample[blk][1][sb] < 0 ? -s->sb_sample[blk][1][sb] : s->sb_sample[blk][1][sb]) >> 15;
                if (a > mR)
                    mR = a;
                if (s->mode == 3 && sb < s->subbands - 1) {
                    s->joint[blk][0] = (s->sb_sample[blk][0][sb] >> 1) + (s->sb_sample[blk][1][sb] >> 1);
                    s->joint[blk][1] = (s->sb_sample[blk][0][sb] >> 1) - (s->sb_sample[blk][1][sb] >> 1);
                    a = (s->joint[blk][0] < 0 ? -s->joint[blk][0] : s->joint[blk][0]) >> 15;
                    if (a > mS)
                        mS = a;
                    a = (s->joint[blk][1] < 0 ? -s->joint[blk][1] : s->joint[blk][1]) >> 15;
                    if (a > mD)
                        mD = a;
                }
            }
        }
        s->sf[0][sb] = 0;
        if (mL > 1) {
            do {
                mL >>= 1;
                s->sf[0][sb]++;
            } while (mL > 1);
        }
        s->scale[0][sb] = 1 << (s->sf[0][sb] + 1);
        if (s->channels > 1) {
            s->sf[1][sb] = 0;
            if (mR > 1) {
                do {
                    mR >>= 1;
                    s->sf[1][sb]++;
                } while (mR > 1);
            }
            s->scale[1][sb] = 1 << (s->sf[1][sb] + 1);
            s->join[sb] = 0;
            if (s->mode == 3 && sb < s->subbands - 1) {
                s->sfSum[sb] = 0;
                if (mS > 1) {
                    do {
                        mS >>= 1;
                        s->sfSum[sb]++;
                    } while (mS > 1);
                }
                s->sfDiff[sb] = 0;
                if (mD > 1) {
                    do {
                        mD >>= 1;
                        s->sfDiff[sb]++;
                    } while (mD > 1);
                }
                if (s->sf[0][sb] + s->sf[1][sb] > s->sfSum[sb] + s->sfDiff[sb]) {
                    s->join[sb] = 1;
                    for (blk = 0; blk < s->blocks; blk++) {
                        s->sb_sample[blk][0][sb] = s->joint[blk][0];
                        s->sb_sample[blk][1][sb] = s->joint[blk][1];
                    }
                    s->sf[0][sb] = s->sfSum[sb];
                    s->sf[1][sb] = s->sfDiff[sb];
                    s->scale[0][sb] = 1 << (s->sf[0][sb] + 1);
                    s->scale[1][sb] = 1 << (s->sf[1][sb] + 1);
                }
            }
        }
    }
}

int sbc_encode(struct sbc_enc *s, struct sbc_buf *pcm, unsigned short *frames, unsigned char *out, unsigned short *len,
               unsigned short cap)
{
    struct sbc_buf in;
    short n;
    int ret;
    unsigned short size;
    unsigned short remain;
    unsigned short flen;
    unsigned int ch;

    ret = 0;
    n = pcm->len;
    remain = n;
    if (sbc_cfgValid(s) == 0)
        return 18;
    in.data = pcm->data;
    in.len = n;
    flen = sbc_frameLen(s);
    if (flen > cap)
        ret = 1;
    else {
        if (s->mode == 0)
            s->channels = 1;
        else
            s->channels = 2;
        size = s->channels * s->subbands * s->blocks * 2;
        *len = 0;
        *frames = 0;
        if (remain < size)
            ret = 24;
        else {
            do {
                if (s->subbands == 4)
                    sbc_analyze4(s, &in);
                else
                    sbc_analyze8(s, &in);
                sbc_scale(s);
                switch (s->mode) {
                case 0:
                case 1:
                    for (ch = 0; ch < s->channels; ch++)
                        sbc_bitAlloc(s, ch);
                    break;
                case 2:
                case 3:
                    sbc_bitAllocStereo(s);
                    break;
                }
                sbc_packHeader(s, out, len);
                sbc_packSamples(s, out, len);
                remain -= size;
                *frames += size;
                if (*len + flen > cap)
                    break;
                in.data += size;
                in.len -= size;
            } while (remain >= size);
        }
    }
    return ret;
}
