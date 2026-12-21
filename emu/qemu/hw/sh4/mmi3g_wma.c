/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "hw/sh4/mmi3g_wma.h"
#include "hw/sh4/mmi3g_aac_tab.h"
#include "hw/sh4/mmi3g_wma_tab.h"

#define BLOCK_MIN_BITS 7
#define BLOCK_MAX_BITS 11
#define BLOCK_MAX 2048
#define NB_SIZES (BLOCK_MAX_BITS - BLOCK_MIN_BITS + 1)
#define HIGH_MAX 16
#define NB_LSP 10
#define SUPERFRAME_MAX 32768
#define NOISE_SIZE 8192
#define LSP_POW_BITS 7
#define MAX_CODES 1336

typedef struct Bits {
    const uint8_t *p;
    unsigned len, pos;
    bool err;
} Bits;

typedef struct Huff {
    int n;
    uint32_t *code;
    uint16_t *sym;
    uint16_t start[25];
} Huff;

struct MMI3GWma {
    int version, rate, channels, bitrate, block_align;
    bool ready, use_exp_vlc, use_bit_reservoir, use_variable_block_len, use_noise_coding;
    int byte_offset_bits;
    unsigned errors;
    Huff exp_huff, hgain_huff, coef_huff[2];
    uint16_t *run_table[2];
    float *level_table[2];
    int exponent_sizes[NB_SIZES];
    uint16_t exponent_bands[NB_SIZES][25];
    int high_band_start[NB_SIZES];
    int coefs_start;
    int coefs_end[NB_SIZES];
    int exponent_high_sizes[NB_SIZES];
    int exponent_high_bands[NB_SIZES][HIGH_MAX];
    int high_band_coded[2][HIGH_MAX];
    int high_band_values[2][HIGH_MAX];
    int frame_len, frame_len_bits, nb_block_sizes;
    bool reset_block_lengths;
    int block_len_bits, next_block_len_bits, prev_block_len_bits;
    int block_len, block_pos;
    bool ms_stereo;
    bool channel_coded[2];
    int exponents_bsize[2];
    bool exponents_initialized[2];
    float exponents[2][BLOCK_MAX];
    float max_exponent[2];
    float coefs1[2][BLOCK_MAX];
    float coefs[2][BLOCK_MAX];
    float output[BLOCK_MAX * 2];
    float windows[NB_SIZES][BLOCK_MAX];
    float frame_out[2][BLOCK_MAX * 2];
    uint8_t last_superframe[SUPERFRAME_MAX + 8];
    int last_bitoffset, last_superframe_len;
    int skip;
    uint8_t in[SUPERFRAME_MAX];
    int in_n;
    float noise_table[NOISE_SIZE];
    int noise_index;
    float noise_mult;
    float lsp_cos_table[BLOCK_MAX];
    float lsp_pow_e_table[256];
    float lsp_pow_m_table1[1 << LSP_POW_BITS];
    float lsp_pow_m_table2[1 << LSP_POW_BITS];
    float tw_pre[NB_SIZES][BLOCK_MAX / 2][2], tw_post[NB_SIZES][BLOCK_MAX / 2][2];
    float tw_fft[BLOCK_MAX / 2][2];
    float fbuf[BLOCK_MAX / 2][2], tbuf[BLOCK_MAX];
    int16_t pcm[BLOCK_MAX * 2];
};

static unsigned getb(Bits *b, int n)
{
    unsigned v = 0;

    while (n--) {
        if (b->pos >= b->len) {
            b->err = true;
            return 0;
        }
        v = v << 1 | ((b->p[b->pos >> 3] >> (7 - (b->pos & 7))) & 1);
        b->pos++;
    }
    return v;
}

static void bits_init(Bits *b, const uint8_t *p, unsigned nbits)
{
    *b = (Bits) { .p = p, .len = nbits };
}

static int bits_left(Bits *b)
{
    return (int)b->len - (int)b->pos;
}

static void huff_build(Huff *h, const uint32_t *codes, const uint8_t *bits, int n)
{
    int k = 0;

    h->n = n;
    h->code = g_new(uint32_t, n);
    h->sym = g_new(uint16_t, n);
    for (int len = 1; len <= 23; len++) {
        h->start[len] = k;
        for (int i = 0; i < n; i++) {
            if (bits[i] == len) {
                h->code[k] = codes[i];
                h->sym[k++] = i;
            }
        }
    }
    h->start[24] = k;
}

static void huff_free(Huff *h)
{
    g_free(h->code);
    g_free(h->sym);
    h->code = NULL;
    h->sym = NULL;
}

static int huff_get(Bits *b, const Huff *h)
{
    uint32_t code = 0;

    for (int len = 1; len <= 23 && !b->err; len++) {
        code = code << 1 | getb(b, 1);
        for (int i = h->start[len]; i < h->start[len + 1]; i++) {
            if (h->code[i] == code) {
                return h->sym[i];
            }
        }
    }
    b->err = true;
    return 0;
}

static int ilog2(unsigned v)
{
    return 31 - __builtin_clz(v | 1);
}

static void tables_free(MMI3GWma *w)
{
    huff_free(&w->exp_huff);
    huff_free(&w->hgain_huff);
    for (int i = 0; i < 2; i++) {
        huff_free(&w->coef_huff[i]);
        g_free(w->run_table[i]);
        g_free(w->level_table[i]);
        w->run_table[i] = NULL;
        w->level_table[i] = NULL;
    }
    w->ready = false;
}

static void coef_init(MMI3GWma *w, int t, const WmaCoefTable *c)
{
    int i = 2, level = 1, k = 0;

    huff_build(&w->coef_huff[t], c->huffcodes, c->huffbits, c->n);
    w->run_table[t] = g_new0(uint16_t, c->n);
    w->level_table[t] = g_new0(float, c->n);
    while (i < c->n) {
        int l = c->levels[k++];

        for (int j = 0; j < l && i < c->n; j++, i++) {
            w->run_table[t][i] = j;
            w->level_table[t][i] = level;
        }
        level++;
    }
}

static void hgain_init(MMI3GWma *w)
{
    uint32_t codes[37];
    uint8_t bits[37];
    uint32_t code = 0;

    for (int i = 0; i < 37; i++) {
        int len = wma_hgain_hufftab[i][1];

        codes[i] = code >> (32 - len);
        bits[i] = len;
        code += 1u << (32 - len);
    }
    huff_build(&w->hgain_huff, codes, bits, 37);
}

static void mdct_init(MMI3GWma *w)
{
    for (int s = 0; s < w->nb_block_sizes; s++) {
        int m = 1 << (w->frame_len_bits - s);
        int h = m / 2;

        for (int i = 0; i < m; i++) {
            w->windows[s][i] = sin((i + 0.5) * M_PI / (2.0 * m));
        }
        for (int k = 0; k < h; k++) {
            w->tw_pre[s][k][0] = cos(-M_PI * (4 * k + 1) / (4.0 * m));
            w->tw_pre[s][k][1] = sin(-M_PI * (4 * k + 1) / (4.0 * m));
            w->tw_post[s][k][0] = cos(-M_PI * k / m);
            w->tw_post[s][k][1] = sin(-M_PI * k / m);
        }
    }
    for (int k = 0; k < BLOCK_MAX / 2; k++) {
        w->tw_fft[k][0] = cos(-2 * M_PI * k / (BLOCK_MAX / 2));
        w->tw_fft[k][1] = sin(-2 * M_PI * k / (BLOCK_MAX / 2));
    }
}

static void fft(MMI3GWma *w, int n, float (*x)[2])
{
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;

        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            float t0 = x[i][0], t1 = x[i][1];

            x[i][0] = x[j][0];
            x[i][1] = x[j][1];
            x[j][0] = t0;
            x[j][1] = t1;
        }
    }
    for (int len = 2; len <= n; len <<= 1) {
        int step = (BLOCK_MAX / 2) / len;

        for (int i = 0; i < n; i += len) {
            for (int k = 0; k < len / 2; k++) {
                float wr = w->tw_fft[k * step][0], wi = w->tw_fft[k * step][1];
                float *u = x[i + k], *v = x[i + k + len / 2];
                float vr = v[0] * wr - v[1] * wi, vi = v[0] * wi + v[1] * wr;

                v[0] = u[0] - vr;
                v[1] = u[1] - vi;
                u[0] += vr;
                u[1] += vi;
            }
        }
    }
}

static void imdct(MMI3GWma *w, int s, const float *in, float *out)
{
    int m = 1 << (w->frame_len_bits - s);
    int h = m / 2;
    float (*t)[2] = w->fbuf;
    float *y = w->tbuf;

    for (int k = 0; k < h; k++) {
        float re = in[2 * k], im = in[m - 1 - 2 * k];
        float pr = w->tw_pre[s][k][0], pi = w->tw_pre[s][k][1];

        t[k][0] = re * pr - im * pi;
        t[k][1] = re * pi + im * pr;
    }
    fft(w, h, t);
    for (int k = 0; k < h; k++) {
        float pr = w->tw_post[s][k][0], pi = w->tw_post[s][k][1];

        y[2 * k] = t[k][1] * pi - t[k][0] * pr;
        y[m - 1 - 2 * k] = t[k][0] * pi + t[k][1] * pr;
    }
    for (int n = 0; n < 2 * m; n++) {
        if (n < m / 2) {
            out[n] = y[n + m / 2];
        } else if (n < 3 * m / 2) {
            out[n] = -y[3 * m / 2 - 1 - n];
        } else {
            out[n] = -y[n - 3 * m / 2];
        }
    }
}

static int frame_len_bits(int rate, int version)
{
    if (rate <= 16000) {
        return 9;
    }
    if (rate <= 22050 || (rate <= 32000 && version == 1)) {
        return 10;
    }
    return 11;
}

static void bands_init(MMI3GWma *w, float high_freq)
{
    w->coefs_start = w->version == 1 ? 3 : 0;
    for (int k = 0; k < w->nb_block_sizes; k++) {
        int block_len = w->frame_len >> k;
        int i, j, pos, lpos, n;

        if (w->version == 1) {
            lpos = 0;
            for (i = 0; i < 25; i++) {
                pos = ((block_len * 2 * wma_critical_freqs[i]) + (w->rate >> 1)) / w->rate;
                pos = MIN(pos, block_len);
                w->exponent_bands[0][i] = pos - lpos;
                if (pos >= block_len) {
                    i++;
                    break;
                }
                lpos = pos;
            }
            w->exponent_sizes[0] = i;
        } else {
            const uint8_t *table = NULL;
            int a = w->frame_len_bits - BLOCK_MIN_BITS - k;

            if (a < 3) {
                if (w->rate >= 44100) {
                    table = exponent_band_44100[a];
                } else if (w->rate >= 32000) {
                    table = exponent_band_32000[a];
                } else if (w->rate >= 22050) {
                    table = exponent_band_22050[a];
                }
            }
            if (table) {
                n = *table++;
                for (i = 0; i < n; i++) {
                    w->exponent_bands[k][i] = table[i];
                }
                w->exponent_sizes[k] = n;
            } else {
                j = 0;
                lpos = 0;
                for (i = 0; i < 25; i++) {
                    pos = ((block_len * 2 * wma_critical_freqs[i]) + (w->rate << 1)) /
                          (4 * w->rate);
                    pos <<= 2;
                    pos = MIN(pos, block_len);
                    if (pos > lpos) {
                        w->exponent_bands[k][j++] = pos - lpos;
                    }
                    if (pos >= block_len) {
                        break;
                    }
                    lpos = pos;
                }
                w->exponent_sizes[k] = j;
            }
        }
        w->coefs_end[k] = (w->frame_len - ((w->frame_len * 9) / 100)) >> k;
        w->high_band_start[k] = (int)((block_len * 2 * high_freq) / w->rate + 0.5);
        n = w->exponent_sizes[k];
        j = 0;
        pos = 0;
        for (i = 0; i < n; i++) {
            int start = pos, end;

            pos += w->exponent_bands[k][i];
            end = pos;
            start = MAX(start, w->high_band_start[k]);
            end = MIN(end, w->coefs_end[k]);
            if (end > start && j < HIGH_MAX) {
                w->exponent_high_bands[k][j++] = end - start;
            }
        }
        w->exponent_high_sizes[k] = j;
    }
}

int mmi3g_wma_init(MMI3GWma *w, int version, int rate, int channels, int bitrate, int block_align,
                   int flags2)
{
    float bps, bps1, high_freq;
    int rate1 = rate, table;

    tables_free(w);
    if (version < 1 || version > 2 || rate <= 0 || rate > 50000 || channels < 1 ||
        channels > 2 || bitrate <= 0 || block_align <= 0 || block_align > SUPERFRAME_MAX) {
        return -1;
    }
    w->version = version;
    w->rate = rate;
    w->channels = channels;
    w->bitrate = bitrate;
    w->block_align = block_align;
    w->use_exp_vlc = flags2 & 1;
    w->use_bit_reservoir = flags2 & 2;
    w->use_variable_block_len = flags2 & 4;
    if (version == 2 && flags2 == 0xd) {
        w->use_variable_block_len = false;
    }
    w->frame_len_bits = frame_len_bits(rate, version);
    w->frame_len = 1 << w->frame_len_bits;
    if (w->use_variable_block_len) {
        int nb = ((flags2 >> 3) & 3) + 1;

        if (bitrate / channels >= 32000) {
            nb += 2;
        }
        nb = MIN(nb, w->frame_len_bits - BLOCK_MIN_BITS);
        w->nb_block_sizes = nb + 1;
    } else {
        w->nb_block_sizes = 1;
    }
    w->use_noise_coding = true;
    high_freq = rate * 0.5;
    if (version == 2) {
        if (rate1 >= 44100) {
            rate1 = 44100;
        } else if (rate1 >= 22050) {
            rate1 = 22050;
        } else if (rate1 >= 16000) {
            rate1 = 16000;
        } else if (rate1 >= 11025) {
            rate1 = 11025;
        } else if (rate1 >= 8000) {
            rate1 = 8000;
        }
    }
    bps = (float)bitrate / (float)(channels * rate);
    w->byte_offset_bits = ilog2((int)(bps * w->frame_len / 8.0 + 0.5)) + 2;
    if (w->byte_offset_bits + 3 > 25) {
        return -1;
    }
    bps1 = channels == 2 ? bps * 1.6 : bps;
    if (rate1 == 44100) {
        if (bps1 >= 0.61) {
            w->use_noise_coding = false;
        } else {
            high_freq *= 0.4;
        }
    } else if (rate1 == 22050) {
        if (bps1 >= 1.16) {
            w->use_noise_coding = false;
        } else if (bps1 >= 0.72) {
            high_freq *= 0.7;
        } else {
            high_freq *= 0.6;
        }
    } else if (rate1 == 16000) {
        high_freq *= bps > 0.5 ? 0.5 : 0.3;
    } else if (rate1 == 11025) {
        high_freq *= 0.7;
    } else if (rate1 == 8000) {
        if (bps <= 0.625) {
            high_freq *= 0.5;
        } else if (bps > 0.75) {
            w->use_noise_coding = false;
        } else {
            high_freq *= 0.65;
        }
    } else {
        if (bps >= 0.8) {
            high_freq *= 0.75;
        } else if (bps >= 0.6) {
            high_freq *= 0.6;
        } else {
            high_freq *= 0.5;
        }
    }
    bands_init(w, high_freq);
    if (w->use_noise_coding) {
        uint32_t seed = 1;
        float norm;

        w->noise_mult = w->use_exp_vlc ? 0.02 : 0.04;
        norm = (1.0 / (float)(1LL << 31)) * sqrt(3) * w->noise_mult;
        for (int i = 0; i < NOISE_SIZE; i++) {
            seed = seed * 314159 + 1;
            w->noise_table[i] = (float)(int32_t)seed * norm;
        }
        hgain_init(w);
    }
    table = 2;
    if (rate >= 32000) {
        if (bps1 < 0.72) {
            table = 0;
        } else if (bps1 < 1.16) {
            table = 1;
        }
    }
    coef_init(w, 0, &wma_coef_tables[table * 2]);
    coef_init(w, 1, &wma_coef_tables[table * 2 + 1]);
    if (w->use_exp_vlc) {
        huff_build(&w->exp_huff, aac_sf_codes, aac_sf_bits, 121);
    } else {
        float b = 1.0;

        for (int i = 0; i < w->frame_len; i++) {
            w->lsp_cos_table[i] = 2.0f * cos(M_PI / w->frame_len * i);
        }
        for (int i = 0; i < 256; i++) {
            w->lsp_pow_e_table[i] = exp2f((i - 126) * -0.25);
        }
        for (int i = (1 << LSP_POW_BITS) - 1; i >= 0; i--) {
            int m = (1 << LSP_POW_BITS) + i;
            float a = 1 / sqrt(sqrt((float)m * (0.5 / (1 << LSP_POW_BITS))));

            w->lsp_pow_m_table1[i] = 2 * a - b;
            w->lsp_pow_m_table2[i] = b - a;
            b = a;
        }
    }
    mdct_init(w);
    w->ready = true;
    mmi3g_wma_reset(w);
    return 0;
}

void mmi3g_wma_reset(MMI3GWma *w)
{
    w->last_bitoffset = 0;
    w->last_superframe_len = 0;
    w->reset_block_lengths = true;
    w->noise_index = 0;
    w->skip = 2 * w->frame_len;
    w->in_n = 0;
    w->exponents_initialized[0] = w->exponents_initialized[1] = false;
    w->max_exponent[0] = w->max_exponent[1] = 1.0;
    w->next_block_len_bits = w->prev_block_len_bits = w->block_len_bits = w->frame_len_bits;
    memset(w->frame_out, 0, sizeof(w->frame_out));
}

static float pow_m1_4(MMI3GWma *w, float x)
{
    union {
        float f;
        uint32_t v;
    } u, t;
    uint32_t e, m;

    u.f = x;
    e = u.v >> 23;
    m = (u.v >> (23 - LSP_POW_BITS)) & ((1 << LSP_POW_BITS) - 1);
    t.v = ((u.v << LSP_POW_BITS) & ((1 << 23) - 1)) | (127 << 23);
    return w->lsp_pow_e_table[e & 255] * (w->lsp_pow_m_table1[m] + w->lsp_pow_m_table2[m] * t.f);
}

static void decode_exp_lsp(MMI3GWma *w, Bits *b, int ch)
{
    float lsp[NB_LSP];
    float val_max = 0;

    for (int i = 0; i < NB_LSP; i++) {
        lsp[i] = wma_lsp_codebook[i][getb(b, i == 0 || i >= 8 ? 3 : 4)];
    }
    for (int i = 0; i < w->block_len; i++) {
        float p = 0.5f, q = 0.5f, v;
        float c = w->lsp_cos_table[i];

        for (int j = 1; j < NB_LSP; j += 2) {
            q *= c - lsp[j - 1];
            p *= c - lsp[j];
        }
        p *= p * (2.0f - c);
        q *= q * (2.0f + c);
        v = pow_m1_4(w, p + q);
        val_max = MAX(val_max, v);
        w->exponents[ch][i] = v;
    }
    w->max_exponent[ch] = val_max;
}

static bool decode_exp_vlc(MMI3GWma *w, Bits *b, int ch)
{
    const uint16_t *ptr = w->exponent_bands[w->frame_len_bits - w->block_len_bits];
    float *q = w->exponents[ch];
    float *q_end = q + w->block_len;
    float max_scale = 0;
    int last_exp;

    if (w->version == 1) {
        float v;
        int n;

        last_exp = getb(b, 5) + 10;
        v = powf(10, last_exp / 16.0f);
        max_scale = v;
        n = *ptr++;
        while (n-- > 0 && q < q_end) {
            *q++ = v;
        }
    } else {
        last_exp = 36;
    }
    while (q < q_end) {
        float v;
        int n;

        last_exp += huff_get(b, &w->exp_huff) - 60;
        if (b->err || last_exp < -60 || last_exp > 95) {
            return false;
        }
        v = powf(10, last_exp / 16.0f);
        max_scale = MAX(max_scale, v);
        n = *ptr++;
        while (n-- > 0 && q < q_end) {
            *q++ = v;
        }
    }
    w->max_exponent[ch] = max_scale;
    return true;
}

static bool run_level(MMI3GWma *w, Bits *b, int t, float *ptr, int num_coefs, int coef_nb_bits)
{
    unsigned mask = w->block_len - 1;
    int offset;

    for (offset = 0; offset < num_coefs; offset++) {
        int code = huff_get(b, &w->coef_huff[t]);

        if (b->err) {
            return false;
        }
        if (code > 1) {
            offset += w->run_table[t][code];
            ptr[offset & mask] = getb(b, 1) ? w->level_table[t][code] : -w->level_table[t][code];
        } else if (code == 1) {
            break;
        } else {
            int level = getb(b, coef_nb_bits);

            offset += getb(b, w->frame_len_bits);
            ptr[offset & mask] = getb(b, 1) ? level : -level;
        }
    }
    return offset <= num_coefs && !b->err;
}

static void window(MMI3GWma *w, float *out)
{
    const float *in = w->output;
    int bl, n;

    if (w->block_len_bits <= w->prev_block_len_bits) {
        const float *win = w->windows[w->frame_len_bits - w->block_len_bits];

        bl = w->block_len;
        for (int i = 0; i < bl; i++) {
            out[i] += in[i] * win[i];
        }
    } else {
        const float *win = w->windows[w->frame_len_bits - w->prev_block_len_bits];

        bl = 1 << w->prev_block_len_bits;
        n = (w->block_len - bl) / 2;
        for (int i = 0; i < bl; i++) {
            out[n + i] += in[n + i] * win[i];
        }
        memcpy(out + n + bl, in + n + bl, n * sizeof(float));
    }
    out += w->block_len;
    in += w->block_len;
    if (w->block_len_bits <= w->next_block_len_bits) {
        const float *win = w->windows[w->frame_len_bits - w->block_len_bits];

        bl = w->block_len;
        for (int i = 0; i < bl; i++) {
            out[i] = in[i] * win[bl - 1 - i];
        }
    } else {
        const float *win = w->windows[w->frame_len_bits - w->next_block_len_bits];

        bl = 1 << w->next_block_len_bits;
        n = (w->block_len - bl) / 2;
        memcpy(out, in, n * sizeof(float));
        for (int i = 0; i < bl; i++) {
            out[n + i] = in[n + i] * win[bl - 1 - i];
        }
        memset(out + n + bl, 0, n * sizeof(float));
    }
}

static bool read_block_len(MMI3GWma *w, Bits *b, int n, int *bits)
{
    int v = getb(b, n);

    if (v >= w->nb_block_sizes) {
        return false;
    }
    *bits = w->frame_len_bits - v;
    return true;
}

static void spectrum(MMI3GWma *w, int ch, int bsize, int total_gain, const int *nb_coefs)
{
    float *coefs1 = w->coefs1[ch], *coefs = w->coefs[ch];
    float *exponents = w->exponents[ch];
    int esize = w->exponents_bsize[ch];
    int n4 = w->block_len / 2;
    float mdct_norm = 1.0f / n4;
    float mult, mult1;
    float exp_power[HIGH_MAX];
    int n, n1, last_high_band = 0;

    if (w->version == 1) {
        mdct_norm *= sqrt(n4);
    }
    mult = pow(10, total_gain * 0.05) / w->max_exponent[ch] * mdct_norm;
    if (!w->use_noise_coding) {
        for (int i = 0; i < w->coefs_start; i++) {
            *coefs++ = 0;
        }
        n = nb_coefs[ch];
        for (int i = 0; i < n; i++) {
            *coefs++ = coefs1[i] * exponents[i << bsize >> esize] * mult;
        }
        n = w->block_len - w->coefs_end[bsize];
        for (int i = 0; i < n; i++) {
            *coefs++ = 0;
        }
        return;
    }
    for (int i = 0; i < w->coefs_start; i++) {
        *coefs++ = w->noise_table[w->noise_index] * exponents[i << bsize >> esize] * mult;
        w->noise_index = (w->noise_index + 1) & (NOISE_SIZE - 1);
    }
    n1 = w->exponent_high_sizes[bsize];
    exponents = w->exponents[ch] + (w->high_band_start[bsize] << bsize >> esize);
    for (int j = 0; j < n1; j++) {
        n = w->exponent_high_bands[bsize][j];
        if (w->high_band_coded[ch][j]) {
            float e2 = 0;

            for (int i = 0; i < n; i++) {
                float v = exponents[i << bsize >> esize];

                e2 += v * v;
            }
            exp_power[j] = e2 / n;
            last_high_band = j;
        }
        exponents += n << bsize >> esize;
    }
    exponents = w->exponents[ch] + (w->coefs_start << bsize >> esize);
    for (int j = -1; j < n1; j++) {
        n = j < 0 ? w->high_band_start[bsize] - w->coefs_start : w->exponent_high_bands[bsize][j];
        if (j >= 0 && w->high_band_coded[ch][j]) {
            mult1 = sqrt(exp_power[j] / exp_power[last_high_band]);
            mult1 *= pow(10, w->high_band_values[ch][j] * 0.05);
            mult1 /= w->max_exponent[ch] * w->noise_mult;
            mult1 *= mdct_norm;
            for (int i = 0; i < n; i++) {
                float noise = w->noise_table[w->noise_index];

                w->noise_index = (w->noise_index + 1) & (NOISE_SIZE - 1);
                *coefs++ = noise * exponents[i << bsize >> esize] * mult1;
            }
        } else {
            for (int i = 0; i < n; i++) {
                float noise = w->noise_table[w->noise_index];

                w->noise_index = (w->noise_index + 1) & (NOISE_SIZE - 1);
                *coefs++ = ((*coefs1++) + noise) * exponents[i << bsize >> esize] * mult;
            }
        }
        exponents += n << bsize >> esize;
    }
    n = w->block_len - w->coefs_end[bsize];
    mult1 = mult * exponents[(-(1 << bsize)) >> esize];
    for (int i = 0; i < n; i++) {
        *coefs++ = w->noise_table[w->noise_index] * mult1;
        w->noise_index = (w->noise_index + 1) & (NOISE_SIZE - 1);
    }
}

static int decode_block(MMI3GWma *w, Bits *b)
{
    int channels = w->channels;
    int nb_coefs[2];
    int bsize, total_gain, coef_nb_bits, n;
    bool any = false;

    if (w->use_variable_block_len) {
        n = ilog2(w->nb_block_sizes - 1) + 1;
        if (w->reset_block_lengths) {
            w->reset_block_lengths = false;
            if (!read_block_len(w, b, n, &w->prev_block_len_bits) ||
                !read_block_len(w, b, n, &w->block_len_bits)) {
                return -1;
            }
        } else {
            w->prev_block_len_bits = w->block_len_bits;
            w->block_len_bits = w->next_block_len_bits;
        }
        if (!read_block_len(w, b, n, &w->next_block_len_bits)) {
            return -1;
        }
    } else {
        w->next_block_len_bits = w->prev_block_len_bits = w->block_len_bits = w->frame_len_bits;
    }
    if (w->frame_len_bits - w->block_len_bits >= w->nb_block_sizes) {
        return -1;
    }
    w->block_len = 1 << w->block_len_bits;
    if (w->block_pos + w->block_len > w->frame_len) {
        return -1;
    }
    w->ms_stereo = channels == 2 && getb(b, 1);
    for (int ch = 0; ch < channels; ch++) {
        w->channel_coded[ch] = getb(b, 1);
        any |= w->channel_coded[ch];
    }
    bsize = w->frame_len_bits - w->block_len_bits;
    if (any) {
        total_gain = 1;
        for (;;) {
            int a;

            if (bits_left(b) < 7) {
                return -1;
            }
            a = getb(b, 7);
            total_gain += a;
            if (a != 127) {
                break;
            }
        }
        coef_nb_bits = total_gain < 15 ? 13 : total_gain < 32 ? 12 : total_gain < 40 ? 11 :
                       total_gain < 45 ? 10 : 9;
        n = w->coefs_end[bsize] - w->coefs_start;
        nb_coefs[0] = nb_coefs[1] = n;
        if (w->use_noise_coding) {
            for (int ch = 0; ch < channels; ch++) {
                if (!w->channel_coded[ch]) {
                    continue;
                }
                for (int i = 0; i < w->exponent_high_sizes[bsize]; i++) {
                    w->high_band_coded[ch][i] = getb(b, 1);
                    if (w->high_band_coded[ch][i]) {
                        nb_coefs[ch] -= w->exponent_high_bands[bsize][i];
                    }
                }
            }
            for (int ch = 0; ch < channels; ch++) {
                bool first = true;
                int val = 0;

                if (!w->channel_coded[ch]) {
                    continue;
                }
                for (int i = 0; i < w->exponent_high_sizes[bsize]; i++) {
                    if (w->high_band_coded[ch][i]) {
                        if (first) {
                            val = getb(b, 7) - 19;
                            first = false;
                        } else {
                            val += wma_hgain_hufftab[huff_get(b, &w->hgain_huff)][0] - 18;
                        }
                        w->high_band_values[ch][i] = val;
                    }
                }
            }
        }
        if (w->block_len_bits == w->frame_len_bits || getb(b, 1)) {
            for (int ch = 0; ch < channels; ch++) {
                if (!w->channel_coded[ch]) {
                    continue;
                }
                if (w->use_exp_vlc) {
                    if (!decode_exp_vlc(w, b, ch)) {
                        return -1;
                    }
                } else {
                    decode_exp_lsp(w, b, ch);
                }
                w->exponents_bsize[ch] = bsize;
                w->exponents_initialized[ch] = true;
            }
        }
        for (int ch = 0; ch < channels; ch++) {
            if (w->channel_coded[ch] && !w->exponents_initialized[ch]) {
                return -1;
            }
        }
        for (int ch = 0; ch < channels; ch++) {
            if (w->channel_coded[ch]) {
                memset(w->coefs1[ch], 0, w->block_len * sizeof(float));
                if (!run_level(w, b, ch == 1 && w->ms_stereo, w->coefs1[ch], nb_coefs[ch],
                               coef_nb_bits)) {
                    return -1;
                }
            }
            if (w->version == 1 && channels >= 2) {
                b->pos = (b->pos + 7) & ~7u;
            }
        }
        for (int ch = 0; ch < channels; ch++) {
            if (w->channel_coded[ch]) {
                spectrum(w, ch, bsize, total_gain, nb_coefs);
            }
        }
        if (w->ms_stereo && w->channel_coded[1]) {
            if (!w->channel_coded[0]) {
                memset(w->coefs[0], 0, sizeof(float) * w->block_len);
                w->channel_coded[0] = true;
            }
            for (int i = 0; i < w->block_len; i++) {
                float a = w->coefs[0][i], c = w->coefs[1][i];

                w->coefs[0][i] = a + c;
                w->coefs[1][i] = a - c;
            }
        }
    }
    for (int ch = 0; ch < channels; ch++) {
        if (w->channel_coded[ch]) {
            imdct(w, bsize, w->coefs[ch], w->output);
        } else if (!(w->ms_stereo && ch == 1)) {
            memset(w->output, 0, sizeof(w->output));
        }
        window(w, &w->frame_out[ch][w->frame_len / 2 + w->block_pos - w->block_len / 2]);
    }
    w->block_pos += w->block_len;
    return w->block_pos >= w->frame_len;
}

static int emit(MMI3GWma *w, MMI3GWmaSink sink, void *opaque)
{
    int skip = MIN(w->skip, w->frame_len);

    w->skip -= skip;
    for (int i = 0; i < w->frame_len; i++) {
        for (int ch = 0; ch < 2; ch++) {
            float v = w->frame_out[ch < w->channels ? ch : 0][i];
            int s = lrintf(v);

            w->pcm[2 * i + ch] = s > 32767 ? 32767 : s < -32768 ? -32768 : s;
        }
    }
    for (int ch = 0; ch < w->channels; ch++) {
        memmove(w->frame_out[ch], w->frame_out[ch] + w->frame_len, w->frame_len * sizeof(float));
    }
    if (sink && skip < w->frame_len) {
        sink(opaque, w->pcm + 2 * skip, w->frame_len - skip, w->rate);
    }
    return w->frame_len - skip;
}

static int decode_frame(MMI3GWma *w, Bits *b, MMI3GWmaSink sink, void *opaque)
{
    int ret;

    w->block_pos = 0;
    do {
        ret = decode_block(w, b);
        if (ret < 0 || b->err) {
            return -1;
        }
    } while (!ret);
    return emit(w, sink, opaque);
}

int mmi3g_wma_flush(MMI3GWma *w, MMI3GWmaSink sink, void *opaque)
{
    int n;

    if (!w->ready || w->skip) {
        return 0;
    }
    n = emit(w, sink, opaque);
    memset(w->frame_out, 0, sizeof(w->frame_out));
    return n;
}

static int superframe(MMI3GWma *w, const uint8_t *buf, MMI3GWmaSink sink, void *opaque)
{
    int size = w->block_align;
    int nb_frames, bit_offset, pos, len, n, frames = 0;
    Bits b;

    bits_init(&b, buf, size * 8);
    if (!w->use_bit_reservoir) {
        return decode_frame(w, &b, sink, opaque);
    }
    getb(&b, 4);
    nb_frames = getb(&b, 4) - (w->last_superframe_len <= 0);
    if (nb_frames <= 0) {
        if (nb_frames < 0 || bits_left(&b) <= 8 ||
            w->last_superframe_len + size - 1 > SUPERFRAME_MAX) {
            return -1;
        }
        for (len = size - 1; len > 0; len--) {
            w->last_superframe[w->last_superframe_len++] = getb(&b, 8);
        }
        return 0;
    }
    bit_offset = getb(&b, w->byte_offset_bits + 3);
    if (bit_offset > bits_left(&b)) {
        return -1;
    }
    if (w->last_superframe_len > 0) {
        uint8_t *q;
        Bits lb;

        if (w->last_superframe_len + ((bit_offset + 7) >> 3) > SUPERFRAME_MAX) {
            return -1;
        }
        q = w->last_superframe + w->last_superframe_len;
        for (len = bit_offset; len > 7; len -= 8) {
            *q++ = getb(&b, 8);
        }
        if (len > 0) {
            *q++ = getb(&b, len) << (8 - len);
        }
        bits_init(&lb, w->last_superframe, w->last_superframe_len * 8 + bit_offset);
        if (w->last_bitoffset > 0) {
            getb(&lb, w->last_bitoffset);
        }
        n = decode_frame(w, &lb, sink, opaque);
        if (n < 0) {
            return -1;
        }
        frames += n;
        nb_frames--;
    }
    pos = bit_offset + 4 + 4 + w->byte_offset_bits + 3;
    if (pos >= SUPERFRAME_MAX * 8 || pos > size * 8) {
        return -1;
    }
    bits_init(&b, buf + (pos >> 3), (size - (pos >> 3)) * 8);
    getb(&b, pos & 7);
    w->reset_block_lengths = true;
    for (int i = 0; i < nb_frames; i++) {
        n = decode_frame(w, &b, sink, opaque);
        if (n < 0) {
            return -1;
        }
        frames += n;
    }
    pos = b.pos + ((bit_offset + 4 + 4 + w->byte_offset_bits + 3) & ~7);
    w->last_bitoffset = pos & 7;
    pos >>= 3;
    len = size - pos;
    if (len > SUPERFRAME_MAX || len < 0) {
        return -1;
    }
    w->last_superframe_len = len;
    memcpy(w->last_superframe, buf + pos, len);
    return frames;
}

int mmi3g_wma_decode(MMI3GWma *w, const uint8_t *p, unsigned len, MMI3GWmaSink sink, void *opaque)
{
    int frames = 0;

    if (!w->ready) {
        return 0;
    }
    while (len) {
        unsigned k = MIN(len, (unsigned)(w->block_align - w->in_n));
        int n;

        memcpy(w->in + w->in_n, p, k);
        w->in_n += k;
        p += k;
        len -= k;
        if (w->in_n < w->block_align) {
            break;
        }
        w->in_n = 0;
        n = superframe(w, w->in, sink, opaque);
        if (n < 0) {
            w->errors++;
            w->last_superframe_len = 0;
            continue;
        }
        frames += n;
    }
    return frames;
}

unsigned mmi3g_wma_errors(MMI3GWma *w)
{
    return w->errors;
}

MMI3GWma *mmi3g_wma_new(void)
{
    return g_new0(MMI3GWma, 1);
}

void mmi3g_wma_free(MMI3GWma *w)
{
    if (w) {
        tables_free(w);
        g_free(w);
    }
}
