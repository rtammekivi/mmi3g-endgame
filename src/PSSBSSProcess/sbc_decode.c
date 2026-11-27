/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

extern const unsigned char sbc_crcTable[256] __asm__("d_08390b10");
extern const int sbc_matrix4[8][4] __asm__("d_08390a60");
extern const int sbc_matrix8[16][8] __asm__("d_08390860");

void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void sbc_crcNibble(struct sbc *s, unsigned char d) __asm__("FUN_0821553c");
void sbc_bitAlloc(struct sbc *s, unsigned char ch) __asm__("FUN_08215598");
void sbc_bitAllocStereo(struct sbc *s) __asm__("FUN_082157dc");
void sbc_flush(struct sbc *s, struct sbc_buf *b) __asm__("FUN_08215be8");
int sbc_decode(struct sbc *s, unsigned char *in, unsigned short len, unsigned short *used, struct sbc_buf *out,
               unsigned short mtu) __asm__("FUN_08215c2c");
#define SYNTH4(ch) \
    do { \
        for (k = 79; k > 7; k--) \
            s->V[ch][k] = s->V[ch][k - 8]; \
        s->V[ch][0] = ((((s->sb_sample[blk][ch][0] + s->sb_sample[blk][ch][3]) >> 13) * sbc_matrix4[0][0]) + (((s->sb_sample[blk][ch][1] + s->sb_sample[blk][ch][2]) >> 13) * sbc_matrix4[0][1])); \
        s->V[ch][1] = ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][3]) >> 13) * sbc_matrix4[1][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][2]) >> 13) * sbc_matrix4[1][1])); \
        s->V[ch][2] = 0; \
        s->V[ch][3] = ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][3]) >> 13) * sbc_matrix4[3][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][2]) >> 13) * sbc_matrix4[3][1])); \
        s->V[ch][4] = ((((s->sb_sample[blk][ch][3] + s->sb_sample[blk][ch][0]) >> 13) * sbc_matrix4[4][0]) + (((s->sb_sample[blk][ch][1] + s->sb_sample[blk][ch][2]) >> 13) * sbc_matrix4[4][1])); \
        s->V[ch][5] = ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][3]) >> 13) * sbc_matrix4[5][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][2]) >> 13) * sbc_matrix4[5][1])); \
        s->V[ch][6] = (((-s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][1]) - s->sb_sample[blk][ch][2]) - s->sb_sample[blk][ch][3]); \
        s->V[ch][7] = ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][3]) >> 13) * sbc_matrix4[7][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][2]) >> 13) * sbc_matrix4[7][1])); \
        x = ((((((s->V[ch][28] + s->V[ch][60]) >> 13) * -848) + (((s->V[ch][32] - s->V[ch][48]) >> 13) * -4444)) + ((((s->V[ch][12] + s->V[ch][76]) >> 13) * -126) + (((s->V[ch][16] - s->V[ch][64]) >> 13) * -358))) + ((s->V[ch][44] >> 13) * -9645)); \
        SBC_OUT(x); \
        x = ((((s->V[ch][65] >> 13) * 100) + ((s->V[ch][77] >> 13) * -90)) + ((((s->V[ch][49] >> 13) * 2544) + ((s->V[ch][61] >> 13) * -1055)) + ((((s->V[ch][33] >> 13) * -6390) + ((s->V[ch][45] >> 13) * -9235)) + ((((s->V[ch][17] >> 13) * -670) + ((s->V[ch][29] >> 13) * -201)) + (((s->V[ch][1] >> 13) * -18) + ((s->V[ch][13] >> 13) * -128)))))); \
        SBC_OUT(x); \
        x = ((((((s->V[ch][18] + s->V[ch][62]) >> 13) * -947) + (((s->V[ch][30] + s->V[ch][50]) >> 13) * 944)) + ((((s->V[ch][2] + s->V[ch][78]) >> 13) * -49) + (((s->V[ch][14] + s->V[ch][66]) >> 13) * -62))) + (((s->V[ch][34] + s->V[ch][46]) >> 13) * -8082)); \
        SBC_OUT(x); \
        x = ((((s->V[ch][67] >> 13) * -128) + ((s->V[ch][79] >> 13) * -18)) + ((((s->V[ch][51] >> 13) * -201) + ((s->V[ch][63] >> 13) * -670)) + ((((s->V[ch][35] >> 13) * -9235) + ((s->V[ch][47] >> 13) * -6390)) + ((((s->V[ch][19] >> 13) * -1055) + ((s->V[ch][31] >> 13) * 2544)) + (((s->V[ch][3] >> 13) * -90) + ((s->V[ch][15] >> 13) * 100)))))); \
        SBC_OUT(x); \
    } while (0)
#define SYNTH8(ch) \
    do { \
        for (k = 159; k > 15; k--) \
            s->V[ch][k] = s->V[ch][k - 16]; \
        s->V[ch][0] = (((((s->sb_sample[blk][ch][2] + s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[0][2]) + (((s->sb_sample[blk][ch][3] + s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[0][3])) + ((((s->sb_sample[blk][ch][0] + s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[0][0]) + (((s->sb_sample[blk][ch][1] + s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[0][1]))); \
        s->V[ch][1] = (((((s->sb_sample[blk][ch][2] - s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[1][2]) + (((s->sb_sample[blk][ch][3] - s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[1][3])) + ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[1][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[1][1]))); \
        s->V[ch][2] = (((((s->sb_sample[blk][ch][2] + s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[2][2]) + (((s->sb_sample[blk][ch][3] + s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[2][3])) + ((((s->sb_sample[blk][ch][7] + s->sb_sample[blk][ch][0]) >> 13) * sbc_matrix8[2][0]) + (((s->sb_sample[blk][ch][1] + s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[2][1]))); \
        s->V[ch][3] = (((((s->sb_sample[blk][ch][2] - s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[3][2]) + (((s->sb_sample[blk][ch][3] - s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[3][3])) + ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[3][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[3][1]))); \
        s->V[ch][4] = 0; \
        s->V[ch][5] = (((((s->sb_sample[blk][ch][2] - s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[5][2]) + (((s->sb_sample[blk][ch][3] - s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[5][3])) + ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[5][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[5][1]))); \
        s->V[ch][6] = (((((s->sb_sample[blk][ch][2] + s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[6][2]) + (((s->sb_sample[blk][ch][3] + s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[6][3])) + ((((s->sb_sample[blk][ch][7] + s->sb_sample[blk][ch][0]) >> 13) * sbc_matrix8[6][0]) + (((s->sb_sample[blk][ch][1] + s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[6][1]))); \
        s->V[ch][7] = (((((s->sb_sample[blk][ch][2] - s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[7][2]) + (((s->sb_sample[blk][ch][3] - s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[7][3])) + ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[7][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[7][1]))); \
        s->V[ch][8] = (((((s->sb_sample[blk][ch][2] + s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[8][2]) + (((s->sb_sample[blk][ch][3] + s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[8][3])) + ((((s->sb_sample[blk][ch][4] + s->sb_sample[blk][ch][0]) >> 13) * sbc_matrix8[8][0]) + (((s->sb_sample[blk][ch][1] + s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[8][1]))); \
        s->V[ch][9] = (((((s->sb_sample[blk][ch][2] - s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[9][2]) + (((s->sb_sample[blk][ch][3] - s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[9][3])) + ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[9][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[9][1]))); \
        s->V[ch][10] = (((((s->sb_sample[blk][ch][2] + s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[10][2]) + (((s->sb_sample[blk][ch][3] + s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[10][3])) + ((((s->sb_sample[blk][ch][7] + s->sb_sample[blk][ch][0]) >> 13) * sbc_matrix8[10][0]) + (((s->sb_sample[blk][ch][1] + s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[10][1]))); \
        s->V[ch][11] = (((((s->sb_sample[blk][ch][2] - s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[11][2]) + (((s->sb_sample[blk][ch][3] - s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[11][3])) + ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[11][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[11][1]))); \
        s->V[ch][12] = (((((((-s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][1]) - s->sb_sample[blk][ch][2]) - s->sb_sample[blk][ch][3]) - s->sb_sample[blk][ch][4]) - s->sb_sample[blk][ch][5]) - s->sb_sample[blk][ch][6]) - s->sb_sample[blk][ch][7]); \
        s->V[ch][13] = (((((s->sb_sample[blk][ch][2] - s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[13][2]) + (((s->sb_sample[blk][ch][3] - s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[13][3])) + ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[13][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[13][1]))); \
        s->V[ch][14] = (((((s->sb_sample[blk][ch][2] + s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[14][2]) + (((s->sb_sample[blk][ch][3] + s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[14][3])) + ((((s->sb_sample[blk][ch][7] + s->sb_sample[blk][ch][0]) >> 13) * sbc_matrix8[14][0]) + (((s->sb_sample[blk][ch][1] + s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[14][1]))); \
        s->V[ch][15] = (((((s->sb_sample[blk][ch][2] - s->sb_sample[blk][ch][5]) >> 13) * sbc_matrix8[15][2]) + (((s->sb_sample[blk][ch][3] - s->sb_sample[blk][ch][4]) >> 13) * sbc_matrix8[15][3])) + ((((s->sb_sample[blk][ch][0] - s->sb_sample[blk][ch][7]) >> 13) * sbc_matrix8[15][0]) + (((s->sb_sample[blk][ch][1] - s->sb_sample[blk][ch][6]) >> 13) * sbc_matrix8[15][1]))); \
        x = ((((((s->V[ch][56] + s->V[ch][120]) >> 13) * -848) + (((s->V[ch][64] - s->V[ch][96]) >> 13) * -4457)) + ((((s->V[ch][24] + s->V[ch][152]) >> 13) * -132) + (((s->V[ch][32] - s->V[ch][128]) >> 13) * -371))) + ((s->V[ch][88] >> 13) * -9631)); \
        SBC_OUT(x); \
        x = ((((s->V[ch][129] >> 13) * 229) + ((s->V[ch][153] >> 13) * -117)) + ((((s->V[ch][97] >> 13) * 3485) + ((s->V[ch][121] >> 13) * -1004)) + ((((s->V[ch][65] >> 13) * -5439) + ((s->V[ch][89] >> 13) * -9529)) + ((((s->V[ch][33] >> 13) * -527) + ((s->V[ch][57] >> 13) * -581)) + (((s->V[ch][1] >> 13) * -11) + ((s->V[ch][25] >> 13) * -138)))))); \
        SBC_OUT(x); \
        x = ((((s->V[ch][130] >> 13) * 108) + ((s->V[ch][154] >> 13) * -97)) + ((((s->V[ch][98] >> 13) * 2560) + ((s->V[ch][122] >> 13) * -1064)) + ((((s->V[ch][66] >> 13) * -6395) + ((s->V[ch][90] >> 13) * -9225)) + ((((s->V[ch][34] >> 13) * -686) + ((s->V[ch][58] >> 13) * -192)) + (((s->V[ch][2] >> 13) * -23) + ((s->V[ch][26] >> 13) * -131)))))); \
        SBC_OUT(x); \
        x = ((((s->V[ch][131] >> 13) * 11) + ((s->V[ch][155] >> 13) * -75)) + ((((s->V[ch][99] >> 13) * 1711) + ((s->V[ch][123] >> 13) * -1043)) + ((((s->V[ch][67] >> 13) * -7288) + ((s->V[ch][91] >> 13) * -8734)) + ((((s->V[ch][35] >> 13) * -836) + ((s->V[ch][59] >> 13) * 322)) + (((s->V[ch][3] >> 13) * -37) + ((s->V[ch][27] >> 13) * -106)))))); \
        SBC_OUT(x); \
        x = ((((((s->V[ch][36] + s->V[ch][124]) >> 13) * -961) + (((s->V[ch][60] + s->V[ch][100]) >> 13) * 959)) + ((((s->V[ch][4] + s->V[ch][156]) >> 13) * -54) + (((s->V[ch][28] + s->V[ch][132]) >> 13) * -60))) + (((s->V[ch][68] + s->V[ch][92]) >> 13) * -8079)); \
        SBC_OUT(x); \
        x = ((((s->V[ch][133] >> 13) * -106) + ((s->V[ch][157] >> 13) * -37)) + ((((s->V[ch][101] >> 13) * 322) + ((s->V[ch][125] >> 13) * -836)) + ((((s->V[ch][69] >> 13) * -8734) + ((s->V[ch][93] >> 13) * -7288)) + ((((s->V[ch][37] >> 13) * -1043) + ((s->V[ch][61] >> 13) * 1711)) + (((s->V[ch][5] >> 13) * -75) + ((s->V[ch][29] >> 13) * 11)))))); \
        SBC_OUT(x); \
        x = ((((s->V[ch][134] >> 13) * -131) + ((s->V[ch][158] >> 13) * -23)) + ((((s->V[ch][102] >> 13) * -192) + ((s->V[ch][126] >> 13) * -686)) + ((((s->V[ch][70] >> 13) * -9225) + ((s->V[ch][94] >> 13) * -6395)) + ((((s->V[ch][38] >> 13) * -1064) + ((s->V[ch][62] >> 13) * 2560)) + (((s->V[ch][6] >> 13) * -97) + ((s->V[ch][30] >> 13) * 108)))))); \
        SBC_OUT(x); \
        x = ((((s->V[ch][135] >> 13) * -138) + ((s->V[ch][159] >> 13) * -11)) + ((((s->V[ch][103] >> 13) * -581) + ((s->V[ch][127] >> 13) * -527)) + ((((s->V[ch][71] >> 13) * -9529) + ((s->V[ch][95] >> 13) * -5439)) + ((((s->V[ch][39] >> 13) * -1004) + ((s->V[ch][63] >> 13) * 3485)) + (((s->V[ch][7] >> 13) * -117) + ((s->V[ch][31] >> 13) * 229)))))); \
        SBC_OUT(x); \
    } while (0)
#define SBC_OUT(x) \
    do { \
        le16_put(ptr, sbc_clip(x)); \
        if (s->channels == 1) \
            ptr += 2; \
        else \
            ptr += 4; \
    } while (0)

static inline short sbc_clip(int x)
{
    int y;

    if (x < 0) {
        unsigned int min = 0xc0000000;

        if (x >= min)
            y = x;
        else
            y = min;
        return y * 2 >> 16;
    }
    if (x <= 0x3fff8000)
        y = x;
    else
        y = 0x3fff8000;
    return y * 2 >> 16;
}

static unsigned short sbc_header(struct sbc *s)
{
    unsigned char *p;
    unsigned int sb;
    unsigned short r;

    p = s->buf;
    s->crc = 0x0f;
    s->crc = sbc_crcTable[s->crc ^ *p];
    s->freq = *p >> 6;
    switch ((*p >> 4) & 3) {
    case 0:
        s->blocks = 4;
        break;
    case 1:
        s->blocks = 8;
        break;
    case 2:
        s->blocks = 12;
        break;
    case 3:
        s->blocks = 16;
        break;
    default:
        return 0;
    }
    s->mode = (*p >> 2) & 3;
    switch (s->mode) {
    case 0:
        s->channels = 1;
        break;
    case 1:
    case 2:
    case 3:
        s->channels = 2;
        break;
    default:
        return 0;
    }
    s->alloc = (*p >> 1) & 1;
    switch (*p++ & 1) {
    case 0:
        s->subbands = 4;
        break;
    case 1:
        s->subbands = 8;
        break;
    default:
        return 0;
    }
    s->crc = sbc_crcTable[s->crc ^ *p];
    s->bitpool = *p++;
    s->crcCheck = *p++;
    s->bitcount = 24;
    r = 3;
    if (s->mode == 3) {
        for (sb = 0; sb < s->subbands - 1; sb++) {
            s->join[sb] = (*p >> (7 - sb)) & 1;
            s->bitcount++;
        }
        s->join[sb] = 0;
        s->bitcount++;
        if (s->bitcount == 32) {
            s->crc = sbc_crcTable[s->crc ^ *p];
            r = 4;
        } else if (s->bitcount != 28)
            r = 0;
    }
    return r;
}

static void sbc_scale(struct sbc *s)
{
    unsigned char *p;
    unsigned int ch;
    unsigned int sb;

    p = s->buf;
    for (ch = 0; ch < s->channels; ch++) {
        for (sb = 0; sb < s->subbands; sb++) {
            if (s->bitcount & 7) {
                s->crc = sbc_crcTable[s->crc ^ *p];
                s->sf[ch][sb] = *p++ & 0x0f;
            } else {
                if (ch == s->channels - 1 && sb == s->subbands - 1)
                    sbc_crcNibble(s, *p);
                s->sf[ch][sb] = *p >> 4;
            }
            s->scale[ch][sb] = 1 << (s->sf[ch][sb] + 1);
            s->bitcount += 4;
        }
    }
}

static unsigned short sbc_readBits(struct sbc *s, unsigned char **pp, unsigned char ch, unsigned char sb)
{
    unsigned short raw = 0;
    unsigned char avail;
    unsigned char nbits = s->bits[ch][sb];
    unsigned char *q;

    do {
        avail = 8 - (s->bitcount & 7);
        q = *pp;
        if (nbits > avail) {
            raw += *q & (0xff >> (8 - avail));
            nbits -= avail;
            s->bitcount += avail;
            if (nbits <= 8)
                raw <<= nbits;
            else
                raw <<= 8;
            (*pp)++;
        } else {
            raw += (*q >> (avail - nbits)) & (0xff >> (8 - nbits));
            s->bitcount += nbits;
            if (nbits == avail)
                (*pp)++;
            nbits = 0;
        }
    } while (nbits != 0);
    return raw;
}

static void sbc_dequant(struct sbc *s)
{
    unsigned char *p;
    unsigned int blk;
    unsigned int ch;
    unsigned int sb;

    p = s->buf;
    for (ch = 0; ch < s->channels; ch++)
        for (sb = 0; sb < s->subbands; sb++)
            s->levels[ch][sb] = (1 << s->bits[ch][sb]) - 1;
    for (blk = 0; blk < s->blocks; blk++)
        for (ch = 0; ch < s->channels; ch++)
            for (sb = 0; sb < s->subbands; sb++) {
                if (s->levels[ch][sb] != 0)
                    s->sb_sample[blk][ch][sb] = s->scale[ch][sb] * ((((sbc_readBits(s, &p, ch, sb) * 2 + 1) << 14) / s->levels[ch][sb]) * 2 - 0x8000);
                else
                    s->sb_sample[blk][ch][sb] = 0;
            }
}

static void sbc_joint(struct sbc *s)
{
    unsigned int sb;
    unsigned int blk;

    for (blk = 0; blk < s->blocks; blk++)
        for (sb = 0; sb < s->subbands; sb++)
            if (s->join[sb] == 1) {
                s->sb_sample[blk][0][sb] += s->sb_sample[blk][1][sb];
                s->sb_sample[blk][1][sb] = s->sb_sample[blk][0][sb] - s->sb_sample[blk][1][sb] * 2;
            }
}

static void sbc_synth4(struct sbc *s, struct sbc_buf *out)
{
    unsigned char *ptr;
    unsigned int blk;
    unsigned int k;
    int x;

    ptr = out->data + out->len;
    for (blk = 0; blk < s->blocks; blk++)
        SYNTH4(0);
    if (s->channels > 1) {
        ptr = out->data + out->len + 2;
        for (blk = 0; blk < s->blocks; blk++)
            SYNTH4(1);
        out->len = ptr - out->data - 2;
    } else
        out->len = ptr - out->data;
}

static void sbc_synth8(struct sbc *s, struct sbc_buf *out)
{
    unsigned int blk;
    unsigned char *ptr;
    unsigned int k;
    int x;

    ptr = out->data + out->len;
    for (blk = 0; blk < s->blocks; blk++)
        SYNTH8(0);
    if (s->channels > 1) {
        ptr = out->data + out->len + 2;
        for (blk = 0; blk < s->blocks; blk++)
            SYNTH8(1);
        out->len = ptr - out->data - 2;
    } else
        out->len = ptr - out->data;
}

int sbc_decode(struct sbc *s, unsigned char *in, unsigned short len, unsigned short *used, struct sbc_buf *out,
               unsigned short mtu)
{
    int ret = 24;
    unsigned short n;
    unsigned short i;
    unsigned short r;

    *used = len;
    s->in = in;
    while (len != 0) {
        n = len <= (unsigned short)(s->need - s->have) ? len : (unsigned short)(s->need - s->have);
        for (i = s->have; n != 0; n--, i++) {
            s->buf[i] = *s->in++;
            len--;
            s->have++;
        }
        if (s->have != s->need)
            continue;
        switch (s->state) {
        case 0:
            do {
                len--;
                if (*s->in == 0x9c) {
                    s->state = 1;
                    s->need = 4;
                    s->in++;
                    break;
                }
                s->in++;
            } while (len != 0);
            break;
        case 1:
            switch (sbc_header(s)) {
            case 3:
                s->in--;
                len++;
            case 4:
                s->state = 2;
                s->need = s->channels * (s->subbands >> 1);
                if (s->bitcount & 7)
                    s->need++;
                s->frameLen = s->channels * s->blocks * s->subbands * 2;
                if (out == 0) {
                    len = *used;
                    ret = 0;
                    sbc_reset(s);
                    goto done;
                }
                out->channels = s->channels;
                out->freq = s->freq;
                break;
            default:
                ret = 1;
                sbc_flush(s, out);
                goto done;
            }
            break;
        case 2:
            sbc_scale(s);
            if (s->crc != s->crcCheck) {
                ret = 1;
                sbc_flush(s, out);
                goto done;
            }
            switch (s->mode) {
            case 0:
                sbc_bitAlloc(s, 0);
                break;
            case 1:
                sbc_bitAlloc(s, 0);
                sbc_bitAlloc(s, 1);
                break;
            case 2:
            case 3:
                sbc_bitAllocStereo(s);
                break;
            default:
                ret = 1;
                sbc_flush(s, out);
                goto done;
            }
            s->state = 3;
            {
                unsigned short bits;

                if (s->mode < 2)
                    bits = s->blocks * s->channels * s->bitpool;
                else
                    bits = s->blocks * s->bitpool;
                s->need = bits >> 3;
                if (bits & 7)
                    s->need++;
            }
            if (s->bitcount & 7) {
                s->in--;
                len++;
                s->need++;
            }
            break;
        case 3:
            sbc_dequant(s);
            if (s->mode == 3)
                sbc_joint(s);
            switch (s->subbands) {
            case 4:
                sbc_synth4(s, out);
                break;
            case 8:
                sbc_synth8(s, out);
                break;
            }
            if (mtu - out->len >= s->frameLen)
                sbc_reset(s);
            else {
                ret = 0;
                sbc_reset(s);
                goto done;
            }
            break;
        }
        s->have = 0;
    }
done:
    *used -= len;
    return ret;
}
