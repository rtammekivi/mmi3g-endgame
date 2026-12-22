/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "hw/sh4/mmi3g_aac.h"
#include "hw/sh4/mmi3g_aac_tab.h"

enum { ONLY_LONG, LONG_START, EIGHT_SHORT, LONG_STOP };
enum { ZERO_HCB = 0, NOISE_HCB = 13, INTENSITY_HCB2 = 14, INTENSITY_HCB = 15 };
enum { ID_SCE, ID_CPE, ID_CCE, ID_LFE, ID_DSE, ID_PCE, ID_FIL, ID_END };

#define MAX_SFB 51
#define MAX_HUFF 289

typedef struct Bits {
    const uint8_t *p;
    unsigned len, pos;
    bool err;
} Bits;

typedef struct Huff {
    int n;
    uint32_t code[MAX_HUFF];
    uint16_t sym[MAX_HUFF];
    uint16_t start[22];
} Huff;

typedef struct Ics {
    int seq, shape, max_sfb, ngroups, nwin, nswb;
    int glen[8];
    const uint16_t *swb;
} Ics;

typedef struct Chan {
    Ics ics;
    uint8_t cb[8][MAX_SFB];
    int sf[8][MAX_SFB];
    int q[1024];
    float coef[1024];
    int tns_nfilt[8];
    int tns_len[8][4], tns_order[8][4], tns_dir[8][4];
    float tns_lpc[8][4][21];
} Chan;

struct MMI3GAac {
    int rate, sri;
    unsigned errors;
    uint32_t seed;
    Chan ch[2];
    float overlap[2][1024];
    int prev_shape[2];
    bool ms_used[8][MAX_SFB];
    Huff sf_huff, spec_huff[11];
    float pow43[8192];
    float win_long[2][1024], win_short[2][128];
    float tw_pre[2][512][2], tw_post[2][512][2], tw_fft[2][512][2];
    int fft_n[2];
    float tbuf[1024], fbuf[512][2];
};

static const int rates[13] = {
    96000, 88200, 64000, 48000, 44100, 32000, 24000, 22050, 16000, 12000, 11025, 8000, 7350,
};

static unsigned getb(Bits *b, int n)
{
    unsigned v = 0;

    while (n--) {
        if (b->pos >= b->len * 8) {
            b->err = true;
            return 0;
        }
        v = v << 1 | ((b->p[b->pos >> 3] >> (7 - (b->pos & 7))) & 1);
        b->pos++;
    }
    return v;
}

static void huff_build(Huff *h, const void *codes, bool wide, const uint8_t *bits, int n)
{
    int k = 0;

    h->n = n;
    for (int len = 1; len <= 20; len++) {
        h->start[len] = k;
        for (int i = 0; i < n; i++) {
            if (bits[i] == len) {
                h->code[k] = wide ? ((const uint32_t *)codes)[i] : ((const uint16_t *)codes)[i];
                h->sym[k++] = i;
            }
        }
    }
    h->start[21] = k;
}

static int huff_get(Bits *b, const Huff *h)
{
    uint32_t code = 0;

    for (int len = 1; len <= 20 && !b->err; len++) {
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

static double bessel_i0(double x)
{
    double s = 1, t = 1;

    for (int k = 1; k < 50; k++) {
        t *= (x / (2 * k)) * (x / (2 * k));
        s += t;
    }
    return s;
}

static void kbd(float *w, int n, double alpha)
{
    double sum = 0, acc = 0;
    double *k = g_new(double, n + 1);

    for (int i = 0; i <= n; i++) {
        double r = (i - n / 2.0) / (n / 2.0);
        k[i] = bessel_i0(M_PI * alpha * sqrt(1.0 - r * r));
        sum += k[i];
    }
    for (int i = 0; i < n; i++) {
        acc += k[i];
        w[i] = sqrt(acc / sum);
    }
    g_free(k);
}

static void tables_init(MMI3GAac *a)
{
    static const int sizes[11] = { 81, 81, 81, 81, 81, 81, 64, 64, 169, 169, 289 };

    huff_build(&a->sf_huff, aac_sf_codes, true, aac_sf_bits, 121);
    for (int i = 0; i < 11; i++) {
        huff_build(&a->spec_huff[i], aac_codes[i], false, aac_bits[i], sizes[i]);
    }
    for (int i = 0; i < 8192; i++) {
        a->pow43[i] = pow(i, 4.0 / 3.0);
    }
    for (int i = 0; i < 1024; i++) {
        a->win_long[0][i] = sin(M_PI / 2048 * (i + 0.5));
    }
    for (int i = 0; i < 128; i++) {
        a->win_short[0][i] = sin(M_PI / 256 * (i + 0.5));
    }
    kbd(a->win_long[1], 1024, 4);
    kbd(a->win_short[1], 128, 6);
    for (int s = 0; s < 2; s++) {
        int m = s ? 128 : 1024;
        int h = m / 2;

        a->fft_n[s] = h;
        for (int k = 0; k < h; k++) {
            a->tw_pre[s][k][0] = cos(-M_PI * (4 * k + 1) / (4.0 * m));
            a->tw_pre[s][k][1] = sin(-M_PI * (4 * k + 1) / (4.0 * m));
            a->tw_post[s][k][0] = cos(-M_PI * k / m);
            a->tw_post[s][k][1] = sin(-M_PI * k / m);
            a->tw_fft[s][k][0] = cos(-2 * M_PI * k / h);
            a->tw_fft[s][k][1] = sin(-2 * M_PI * k / h);
        }
    }
}

static void fft(MMI3GAac *a, int s, float (*x)[2])
{
    int n = a->fft_n[s];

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
        int step = n / len;

        for (int i = 0; i < n; i += len) {
            for (int k = 0; k < len / 2; k++) {
                float wr = a->tw_fft[s][k * step][0], wi = a->tw_fft[s][k * step][1];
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

static void imdct(MMI3GAac *a, int s, const float *in, float *out)
{
    int m = s ? 128 : 1024;
    int h = m / 2;
    float (*t)[2] = a->fbuf;
    float *y = a->tbuf;
    float scale = 2.0f / (2 * m);

    for (int k = 0; k < h; k++) {
        float re = in[2 * k], im = in[m - 1 - 2 * k];
        float pr = a->tw_pre[s][k][0], pi = a->tw_pre[s][k][1];

        t[k][0] = re * pr - im * pi;
        t[k][1] = re * pi + im * pr;
    }
    fft(a, s, t);
    for (int k = 0; k < h; k++) {
        float pr = a->tw_post[s][k][0], pi = a->tw_post[s][k][1];

        y[2 * k] = (t[k][0] * pr - t[k][1] * pi) * scale;
        y[m - 1 - 2 * k] = -(t[k][0] * pi + t[k][1] * pr) * scale;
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

static bool ics_info(MMI3GAac *a, Bits *b, Ics *s)
{
    getb(b, 1);
    s->seq = getb(b, 2);
    s->shape = getb(b, 1);
    if (s->seq == EIGHT_SHORT) {
        int grouping;

        s->max_sfb = getb(b, 4);
        grouping = getb(b, 7);
        s->nwin = 8;
        s->ngroups = 1;
        s->glen[0] = 1;
        for (int i = 0; i < 7; i++) {
            if ((grouping >> (6 - i)) & 1) {
                s->glen[s->ngroups - 1]++;
            } else {
                s->glen[s->ngroups++] = 1;
            }
        }
        s->swb = aac_swb_128[a->sri];
        s->nswb = aac_num_swb_128[a->sri];
    } else {
        s->max_sfb = getb(b, 6);
        if (getb(b, 1)) {
            return false;
        }
        s->nwin = 1;
        s->ngroups = 1;
        s->glen[0] = 1;
        s->swb = aac_swb_1024[a->sri];
        s->nswb = aac_num_swb_1024[a->sri];
    }
    return !b->err && s->max_sfb <= s->nswb;
}

static bool section_data(Bits *b, Chan *c)
{
    Ics *s = &c->ics;
    int bits = s->seq == EIGHT_SHORT ? 3 : 5;
    int esc = (1 << bits) - 1;

    for (int g = 0; g < s->ngroups; g++) {
        int k = 0;

        while (k < s->max_sfb && !b->err) {
            int cb = getb(b, 4), len = 0, inc;

            if (cb == 12) {
                return false;
            }
            do {
                inc = getb(b, bits);
                len += inc;
            } while (inc == esc && !b->err);
            if (k + len > s->max_sfb) {
                return false;
            }
            while (len--) {
                c->cb[g][k++] = cb;
            }
        }
        for (; k < MAX_SFB; k++) {
            c->cb[g][k] = ZERO_HCB;
        }
    }
    return !b->err;
}

static bool scale_factors(MMI3GAac *a, Bits *b, Chan *c, int gain)
{
    Ics *s = &c->ics;
    int sf = gain, is = 0, noise = gain - 90;
    bool first = true;

    for (int g = 0; g < s->ngroups; g++) {
        for (int k = 0; k < s->max_sfb; k++) {
            switch (c->cb[g][k]) {
            case ZERO_HCB:
                c->sf[g][k] = 0;
                break;
            case INTENSITY_HCB:
            case INTENSITY_HCB2:
                is += huff_get(b, &a->sf_huff) - 60;
                c->sf[g][k] = is;
                break;
            case NOISE_HCB:
                if (first) {
                    noise += (int)getb(b, 9) - 256;
                    first = false;
                } else {
                    noise += huff_get(b, &a->sf_huff) - 60;
                }
                c->sf[g][k] = noise;
                break;
            default:
                sf += huff_get(b, &a->sf_huff) - 60;
                if (sf < 0 || sf > 255) {
                    return false;
                }
                c->sf[g][k] = sf;
                break;
            }
        }
    }
    return !b->err;
}

static bool tns_data(Bits *b, Chan *c)
{
    Ics *s = &c->ics;
    bool sh = s->seq == EIGHT_SHORT;

    for (int w = 0; w < s->nwin; w++) {
        int res;

        c->tns_nfilt[w] = getb(b, sh ? 1 : 2);
        if (!c->tns_nfilt[w]) {
            continue;
        }
        res = getb(b, 1) + 3;
        for (int f = 0; f < c->tns_nfilt[w]; f++) {
            int order, nbits;
            double iq = ((1 << (res - 1)) - 0.5) / (M_PI / 2);
            double iqm = ((1 << (res - 1)) + 0.5) / (M_PI / 2);
            double par[32], lpc[33], tmp[33];

            c->tns_len[w][f] = getb(b, sh ? 4 : 6);
            order = c->tns_order[w][f] = getb(b, sh ? 3 : 5);
            if (order > 20) {
                return false;
            }
            if (!order) {
                continue;
            }
            c->tns_dir[w][f] = getb(b, 1);
            nbits = res - getb(b, 1);
            for (int i = 0; i < order; i++) {
                int v = getb(b, nbits);

                if (v & (1 << (nbits - 1))) {
                    v -= 1 << nbits;
                }
                par[i] = sin(v / (v >= 0 ? iq : iqm));
            }
            lpc[0] = 1;
            for (int m = 1; m <= order; m++) {
                for (int i = 1; i < m; i++) {
                    tmp[i] = lpc[i] + par[m - 1] * lpc[m - i];
                }
                for (int i = 1; i < m; i++) {
                    lpc[i] = tmp[i];
                }
                lpc[m] = par[m - 1];
            }
            for (int i = 0; i <= order; i++) {
                c->tns_lpc[w][f][i] = lpc[i];
            }
        }
    }
    return !b->err;
}

static bool spectral_data(MMI3GAac *a, Bits *b, Chan *c)
{
    static const int lav[11] = { 1, 1, 2, 2, 4, 4, 7, 7, 12, 12, 16 };
    Ics *s = &c->ics;
    int win = 0;

    memset(c->q, 0, sizeof(c->q));
    for (int g = 0; g < s->ngroups; g++) {
        for (int k = 0; k < s->max_sfb; k++) {
            int cb = c->cb[g][k];
            int width = s->swb[k + 1] - s->swb[k];
            int dim = cb < 5 ? 4 : 2;
            bool uns = cb == 3 || cb == 4 || cb >= 7;
            int mod, off;

            if (cb == ZERO_HCB || cb >= NOISE_HCB) {
                continue;
            }
            mod = uns ? lav[cb - 1] + 1 : 2 * lav[cb - 1] + 1;
            off = uns ? 0 : lav[cb - 1];
            for (int w = 0; w < s->glen[g]; w++) {
                int *q = c->q + (win + w) * 128 + s->swb[k];

                for (int j = 0; j < width; j += dim) {
                    int idx = huff_get(b, &a->spec_huff[cb - 1]);
                    int v[4];

                    if (dim == 4) {
                        v[0] = idx / (mod * mod * mod) - off;
                        v[1] = idx / (mod * mod) % mod - off;
                        v[2] = idx / mod % mod - off;
                        v[3] = idx % mod - off;
                    } else {
                        v[0] = idx / mod - off;
                        v[1] = idx % mod - off;
                    }
                    if (uns) {
                        for (int i = 0; i < dim; i++) {
                            if (v[i] && getb(b, 1)) {
                                v[i] = -v[i];
                            }
                        }
                    }
                    if (cb == 11) {
                        for (int i = 0; i < 2; i++) {
                            if (abs(v[i]) == 16) {
                                int n = 4;

                                while (getb(b, 1) && n < 13 && !b->err) {
                                    n++;
                                }
                                v[i] = (v[i] < 0 ? -1 : 1) * ((1 << n) + (int)getb(b, n));
                            }
                        }
                    }
                    for (int i = 0; i < dim; i++) {
                        q[j + i] = v[i];
                    }
                    if (b->err) {
                        return false;
                    }
                }
            }
        }
        win += s->glen[g];
    }
    return true;
}

static void dequant(MMI3GAac *a, Chan *c)
{
    Ics *s = &c->ics;
    int win = 0;

    memset(c->coef, 0, sizeof(c->coef));
    for (int g = 0; g < s->ngroups; g++) {
        for (int k = 0; k < s->max_sfb; k++) {
            int cb = c->cb[g][k];
            float gain;

            if (cb == ZERO_HCB || cb >= NOISE_HCB) {
                continue;
            }
            gain = exp2f(0.25f * (c->sf[g][k] - 100));
            for (int w = 0; w < s->glen[g]; w++) {
                int base = (win + w) * 128;

                for (int j = s->swb[k]; j < s->swb[k + 1]; j++) {
                    int v = c->q[base + j];
                    int m = MIN(abs(v), 8191);

                    c->coef[base + j] = (v < 0 ? -a->pow43[m] : a->pow43[m]) * gain;
                }
            }
        }
        win += s->glen[g];
    }
}

static float noise_rand(MMI3GAac *a)
{
    a->seed = a->seed * 1664525u + 1013904223u;
    return (int32_t)a->seed / 2147483648.0f;
}

static void pns(MMI3GAac *a, Chan *c, Chan *l)
{
    Ics *s = &c->ics;
    int win = 0;

    for (int g = 0; g < s->ngroups; g++) {
        for (int k = 0; k < s->max_sfb; k++) {
            if (c->cb[g][k] != NOISE_HCB) {
                continue;
            }
            for (int w = 0; w < s->glen[g]; w++) {
                float *x = c->coef + (win + w) * 128 + s->swb[k];
                int width = s->swb[k + 1] - s->swb[k];
                float e = 0, scale;

                if (l && l->cb[g][k] == NOISE_HCB && a->ms_used[g][k]) {
                    memcpy(x, l->coef + (win + w) * 128 + s->swb[k], width * sizeof(float));
                } else {
                    for (int j = 0; j < width; j++) {
                        x[j] = noise_rand(a);
                    }
                }
                for (int j = 0; j < width; j++) {
                    e += x[j] * x[j];
                }
                scale = e > 0 ? exp2f(0.25f * c->sf[g][k]) / sqrtf(e) : 0;
                for (int j = 0; j < width; j++) {
                    x[j] *= scale;
                }
            }
        }
        win += s->glen[g];
    }
}

static void stereo(MMI3GAac *a, Chan *l, Chan *r, int ms_present)
{
    Ics *s = &l->ics;
    int win = 0;

    for (int g = 0; g < s->ngroups; g++) {
        for (int k = 0; k < s->max_sfb; k++) {
            int cbl = l->cb[g][k], cbr = r->cb[g][k];

            for (int w = 0; w < s->glen[g]; w++) {
                float *x = l->coef + (win + w) * 128, *y = r->coef + (win + w) * 128;

                if (cbr == INTENSITY_HCB || cbr == INTENSITY_HCB2) {
                    float sc = exp2f(-0.25f * r->sf[g][k]);
                    int inv = cbr == INTENSITY_HCB2 ? -1 : 1;

                    if (ms_present == 1 && a->ms_used[g][k]) {
                        inv = -inv;
                    }
                    for (int j = s->swb[k]; j < s->swb[k + 1]; j++) {
                        y[j] = x[j] * sc * inv;
                    }
                } else if (a->ms_used[g][k] && cbl != NOISE_HCB && cbr != NOISE_HCB) {
                    for (int j = s->swb[k]; j < s->swb[k + 1]; j++) {
                        float m = x[j], d = y[j];

                        x[j] = m + d;
                        y[j] = m - d;
                    }
                }
            }
        }
        win += s->glen[g];
    }
}

static void tns(MMI3GAac *a, Chan *c)
{
    Ics *s = &c->ics;
    bool sh = s->seq == EIGHT_SHORT;
    int tmax = (sh ? aac_tns_max_128 : aac_tns_max_1024)[a->sri];

    for (int w = 0; w < s->nwin; w++) {
        int top = s->nswb;

        for (int f = 0; f < c->tns_nfilt[w]; f++) {
            int bottom = MAX(top - c->tns_len[w][f], 0);
            int order = c->tns_order[w][f];
            int start = s->swb[MIN(MIN(bottom, tmax), s->max_sfb)];
            int end = s->swb[MIN(MIN(top, tmax), s->max_sfb)];
            float st[32] = { 0 };
            float *x = c->coef + w * 128;
            int i, inc;

            top = bottom;
            if (!order || end <= start) {
                continue;
            }
            inc = c->tns_dir[w][f] ? -1 : 1;
            i = c->tns_dir[w][f] ? end - 1 : start;
            for (int n = 0; n < end - start; n++, i += inc) {
                float y = x[i];

                for (int j = 1; j <= order; j++) {
                    y -= c->tns_lpc[w][f][j] * st[j - 1];
                }
                memmove(st + 1, st, (order - 1) * sizeof(float));
                st[0] = y;
                x[i] = y;
            }
        }
    }
}

static void filterbank(MMI3GAac *a, Chan *c, int ch, float *out)
{
    Ics *s = &c->ics;
    float *ov = a->overlap[ch];
    const float *lp = a->win_long[a->prev_shape[ch]], *lc = a->win_long[s->shape];
    const float *sp = a->win_short[a->prev_shape[ch]], *sc = a->win_short[s->shape];
    float buf[2048], t[256];

    if (s->seq == EIGHT_SHORT) {
        memset(buf, 0, sizeof(buf));
        for (int w = 0; w < 8; w++) {
            const float *rise = w ? sc : sp;
            float *o = buf + 448 + w * 128;

            imdct(a, 1, c->coef + w * 128, t);
            for (int i = 0; i < 128; i++) {
                o[i] += t[i] * rise[i];
                o[128 + i] += t[128 + i] * sc[127 - i];
            }
        }
    } else {
        imdct(a, 0, c->coef, buf);
        for (int i = 0; i < 1024; i++) {
            if (s->seq == LONG_STOP) {
                buf[i] *= i < 448 ? 0 : i < 576 ? sp[i - 448] : 1;
            } else {
                buf[i] *= lp[i];
            }
            if (s->seq == LONG_START) {
                buf[1024 + i] *= i < 448 ? 1 : i < 576 ? sc[127 - (i - 448)] : 0;
            } else {
                buf[1024 + i] *= lc[1023 - i];
            }
        }
    }
    for (int i = 0; i < 1024; i++) {
        out[i] = buf[i] + ov[i];
        ov[i] = buf[1024 + i];
    }
    a->prev_shape[ch] = s->shape;
}

static bool channel_stream(MMI3GAac *a, Bits *b, Chan *c, bool common)
{
    int gain = getb(b, 8);
    int npulse = 0, poff[4], pamp[4];

    if (!common && !ics_info(a, b, &c->ics)) {
        return false;
    }
    if (!section_data(b, c) || !scale_factors(a, b, c, gain)) {
        return false;
    }
    if (getb(b, 1)) {
        int sfb;

        if (c->ics.seq == EIGHT_SHORT) {
            return false;
        }
        npulse = getb(b, 2) + 1;
        sfb = getb(b, 6);
        if (sfb >= c->ics.nswb) {
            return false;
        }
        for (int i = 0; i < npulse; i++) {
            poff[i] = (i ? poff[i - 1] : c->ics.swb[sfb]) + getb(b, 5);
            pamp[i] = getb(b, 4);
        }
    }
    memset(c->tns_nfilt, 0, sizeof(c->tns_nfilt));
    if (getb(b, 1) && !tns_data(b, c)) {
        return false;
    }
    if (getb(b, 1)) {
        return false;
    }
    if (!spectral_data(a, b, c)) {
        return false;
    }
    for (int i = 0; i < npulse; i++) {
        if (poff[i] < 1024) {
            c->q[poff[i]] += c->q[poff[i]] > 0 ? pamp[i] : -pamp[i];
        }
    }
    dequant(a, c);
    return true;
}

static bool element_cpe(MMI3GAac *a, Bits *b)
{
    Chan *l = &a->ch[0], *r = &a->ch[1];
    bool common = getb(b, 1);
    int ms = 0;

    memset(a->ms_used, 0, sizeof(a->ms_used));
    if (common) {
        if (!ics_info(a, b, &l->ics)) {
            return false;
        }
        r->ics = l->ics;
        ms = getb(b, 2);
        if (ms == 3) {
            return false;
        }
        for (int g = 0; g < l->ics.ngroups; g++) {
            for (int k = 0; k < l->ics.max_sfb; k++) {
                a->ms_used[g][k] = ms == 2 || (ms == 1 && getb(b, 1));
            }
        }
    }
    if (!channel_stream(a, b, l, common) || !channel_stream(a, b, r, common)) {
        return false;
    }
    pns(a, l, NULL);
    pns(a, r, common ? l : NULL);
    if (common) {
        stereo(a, l, r, ms);
    }
    tns(a, l);
    tns(a, r);
    return true;
}

static void skip_bytes(Bits *b, int n)
{
    b->pos += n * 8;
    if (b->pos > b->len * 8) {
        b->err = true;
    }
}

MMI3GAac *mmi3g_aac_new(void)
{
    MMI3GAac *a = g_new0(MMI3GAac, 1);

    tables_init(a);
    mmi3g_aac_set_rate(a, 44100);
    mmi3g_aac_reset(a);
    return a;
}

void mmi3g_aac_free(MMI3GAac *a)
{
    g_free(a);
}

void mmi3g_aac_reset(MMI3GAac *a)
{
    memset(a->overlap, 0, sizeof(a->overlap));
    a->prev_shape[0] = a->prev_shape[1] = 0;
    a->seed = 0x1f2e3d4c;
}

void mmi3g_aac_set_rate(MMI3GAac *a, int rate)
{
    for (int i = 0; i < 13; i++) {
        if (rates[i] == rate) {
            a->sri = i;
            a->rate = rate;
        }
    }
}

int mmi3g_aac_asc(MMI3GAac *a, const uint8_t *p, unsigned len)
{
    Bits b = { .p = p, .len = len };
    int aot = getb(&b, 5);
    int sri = getb(&b, 4);
    int chans;

    if (sri == 15) {
        mmi3g_aac_set_rate(a, getb(&b, 24));
    } else if (sri < 13) {
        mmi3g_aac_set_rate(a, rates[sri]);
    }
    chans = getb(&b, 4);
    return b.err || aot != 2 ? -1 : chans;
}

int mmi3g_aac_decode(MMI3GAac *a, const uint8_t *p, unsigned len, int16_t *pcm, int *rate)
{
    Bits b = { .p = p, .len = len };
    float out[2][1024];
    int nch = 0;

    for (;;) {
        int id = getb(&b, 3);
        int n;

        if (b.err || id == ID_END) {
            break;
        }
        switch (id) {
        case ID_SCE:
        case ID_LFE:
            getb(&b, 4);
            if (!channel_stream(a, &b, &a->ch[0], false)) {
                goto fail;
            }
            if (nch == 0) {
                pns(a, &a->ch[0], NULL);
                tns(a, &a->ch[0]);
                filterbank(a, &a->ch[0], 0, out[0]);
                nch = 1;
            }
            break;
        case ID_CPE:
            getb(&b, 4);
            if (!element_cpe(a, &b)) {
                goto fail;
            }
            if (nch == 0) {
                filterbank(a, &a->ch[0], 0, out[0]);
                filterbank(a, &a->ch[1], 1, out[1]);
                nch = 2;
            }
            break;
        case ID_DSE: {
            bool align;

            getb(&b, 4);
            align = getb(&b, 1);
            n = getb(&b, 8);
            if (n == 255) {
                n += getb(&b, 8);
            }
            if (align) {
                b.pos = (b.pos + 7) & ~7u;
            }
            skip_bytes(&b, n);
            break;
        }
        case ID_FIL:
            n = getb(&b, 4);
            if (n == 15) {
                n += getb(&b, 8) - 1;
            }
            skip_bytes(&b, n);
            break;
        default:
            goto fail;
        }
        if (b.err) {
            goto fail;
        }
    }
    if (!nch) {
        goto fail;
    }
    for (int i = 0; i < MMI3G_AAC_FRAME; i++) {
        for (int c = 0; c < 2; c++) {
            float v = out[nch == 2 ? c : 0][i];

            pcm[2 * i + c] = v > 32767 ? 32767 : v < -32768 ? -32768 : lrintf(v);
        }
    }
    *rate = a->rate;
    return MMI3G_AAC_FRAME;
fail:
    a->errors++;
    return -1;
}

unsigned mmi3g_aac_errors(MMI3GAac *a)
{
    return a->errors;
}
