typedef struct AnsEncoder {
    char *f0;
    char *f4;
    char *f8;
    unsigned int f12;
    int f16;
    int f20;
    int frame;
    int preshift;
    int history;
    int lastShift;
    int shift;
    int total;
    int *buf;
    int *offset;
    int *f56;
    unsigned short *out;
    unsigned int *mask;
    int f68;
} AnsEncoder;

extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void internStarRec_PAL_free(void *p);
extern int StarRec_PAL_GetEndianess(void);
extern int abs(int x);
extern int ans_put_bits(AnsEncoder *h, void *dst, int *count, unsigned int v, int bits) __asm__("FUN_00035390")
    __attribute__((visibility("hidden")));

static inline int ans_put_count(AnsEncoder *h, void *dst, int *count, unsigned int n)
{
    _Bool found = 0;
    int rc = 0;
    int bit;
    int nbits;

    if (h == 0)
        rc = 1;
    else if (dst == 0)
        rc = 1;
    else if (n == 0)
        rc = 1;
    else if (n >= (unsigned int)h->frame)
        rc = 1;
    else if (ans_put_bits(h, dst, count, 5, 2) != 0)
        rc = 3;
    else {
        bit = 31;
        do {
            unsigned int m = 1u << bit;

            if (n & m) {
                bit++;
                found = 1;
            }
            bit--;
        } while ((bit >= 0) & !found);
        nbits = bit + 1;
        if (ans_put_bits(h, dst, count, nbits, 2) != 0)
            rc = 3;
        else if (ans_put_bits(h, dst, count, n & h->mask[nbits], nbits) != 0)
            rc = 3;
    }
    return rc;
}

static inline int ans_common_shift(int *buf, int n)
{
    int zeros = 0;
    int all = 0;
    _Bool odd = 0;
    int i = 0;

    if (buf != 0) {
        if (n > 0) {
            for (i = zeros; (i < n) & !odd; i++) {
                all |= buf[i];
                if (all & 1) {
                    i++;
                    odd = 1;
                }
            }
            if (all != 0) {
                zeros = 0;
                while ((all & 1) == 0) {
                    all >>= 1;
                    zeros++;
                }
                if (zeros != 0) {
                    for (i = 0; i < n; i++)
                        buf[i] >>= zeros;
                }
            } else
                zeros = 32;
        }
    }
    return zeros;
}

static inline int ans_min(int a, int b)
{
    return a < b ? a : b;
}

static inline int ans_choose(int *buf, int n, int offset, int *best, int *first)
{
    int s0 = 0;
    int s1 = 0;
    int s2 = 0;
    int s3 = 0;
    int i = 0;

    if (buf != 0) {
        if (n > 0) {
            int m;
            int p0 = buf[-1] - offset;
            int d1 = buf[-1] - buf[-2];
            int d2 = d1 - (buf[-2] - buf[-3]);

            for (i = 0; i < n; i++) {
                int e0;
                int e1;
                int e2;
                int e3;

                e0 = buf[i] - offset;
                s0 += abs(e0);
                e1 = e0 - p0;
                s1 += abs(e1);
                e2 = e1 - d1;
                s2 += abs(e2);
                e3 = e2 - d2;
                e3 = abs(e3);
                s3 += e3;
                p0 = e0;
                d1 = e1;
                d2 = e2;
            }
            if (s0 < ans_min(ans_min(s1, s2), s3)) {
                m = s0;
                i = 0;
            } else if (s1 < ans_min(s2, s3)) {
                m = s1;
                i = 1;
            } else if (s2 < s3) {
                m = s2;
                i = 2;
            } else {
                m = s3;
                i = 3;
            }
            *best = m;
            *first = s0;
        }
    }
    return i;
}

static inline void ans_estimate(int best, int first, int n, int *width, int *shift)
{
    int s = 0;

    if (best < 0)
        *width = 0;
    else {
        int q;
        int w;

        if (best <= 0x20ffbd)
            q = best * 993 / (n * 1013);
        else
            q = best / (n * 1013) * 993;
        w = -1;
        *width = w;
        if (q > 0) {
            do {
                q >>= 1;
                w++;
            } while (q > 0);
            *width = w;
        }
    }
    if (*width < 0)
        *width = 0;
    if (first < 0)
        s = 0;
    else {
        unsigned int v;

        if (first <= 1837)
            v = (first * first * 636 / (n * n) - 875) / 420;
        else if (first <= 0x927b)
            v = first * first / 420 * 636 / (n * n) - 2;
        else if (first <= 0x493df) {
            int t = first >> 3;

            v = (t * t / 420 * 636 / (n * n)) << 6;
        } else if (first <= 0x249eff) {
            int t = first >> 6;

            v = (t * t / 420 * 636 / (n * n)) << 12;
        } else {
            v = first / n;
            v = (int)v * (int)v / 267120;
        }
        s = -1;
        while ((int)v > 0) {
            v >>= 2;
            s++;
        }
        if (s < 0)
            s = 0;
    }
    *shift = s;
    if (s > *width)
        *shift = *width;
}

int StarRec_ANS_Encoder_Encode(AnsEncoder *h, const short *src, unsigned int n, void *dst, int *count)
{
    int best;
    int first;
    unsigned short *out;
    int *buf;
    unsigned int offset;
    int mode;
    int round;
    int d;
    int cnt;
    int i;
    unsigned int offset0 = 0;
    int width = 0;
    int shift = 0;
    int allocated = 0;
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (src == 0)
        rc = 1;
    else if (h->out == 0)
        rc = 1;
    else if (h->buf == 0)
        rc = 1;
    else if (h->frame <= 0)
        rc = 1;
    else if (n == 0)
        rc = 1;
    else if (n > (unsigned int)h->frame)
        rc = 1;
    else if (dst == 0)
        rc = 1;
    else if (count == 0)
        rc = 1;
    else if (*count != 0)
        rc = 1;
    else {
        buf = h->buf;
        out = h->out;
        if (n < (unsigned int)h->frame) {
            out = (unsigned short *)internStarRec_PAL_calloc(n, 2);
            if (out == 0)
                rc = 2;
            else
                allocated = 1;
        }
        if (out == 0)
            rc = 3;
        else {
            for (i = 0; i < (int)n; i++)
                out[i] = src[i];
            h->total += n;
            if (StarRec_PAL_GetEndianess() == 1) {
                unsigned short *p = out;

                for (i = 0; i < (int)n; i++) {
                    *p = (*p & 0xff) << 8 | (*p & 0xff00) >> 8;
                    p++;
                }
            }
            {
                const short *p = (const short *)out;

                for (i = 0; i < (int)n; i++)
                    h->buf[i] = *p++;
            }
            if ((int)n < h->frame) {
                if (ans_put_count(h, dst, count, n) != 0)
                    rc = 3;
            }
            cnt = n;
            if (h->preshift != 0) {
                round = 1 << (h->preshift - 1);
                for (i = 0; i < cnt; i++)
                    buf[i] = (buf[i] + round) >> h->preshift;
            }
            h->shift = h->preshift + ans_common_shift(buf, cnt);
            if (h->shift > 32)
                h->shift = 32;
            offset = *h->offset;
            offset0 = offset;
            if (h->shift == 32) {
                mode = 8;
                h->shift = h->lastShift;
            } else {
                mode = ans_choose(buf, cnt, offset, &best, &first);
                ans_estimate(best, first, cnt, &width, &shift);
                if (shift > 0) {
                    round = 1 << (shift - 1);
                    for (i = 0; i < cnt; i++)
                        buf[i] = (buf[i] + round) >> shift;
                    h->shift += shift;
                    if (h->shift != 0)
                        offset = (offset0 >> (h->shift - 1)) >> 1;
                    else
                        offset = offset0;
                    width -= shift;
                }
            }
            if (h->shift != h->lastShift) {
                if (ans_put_bits(h, dst, count, 6, 2) != 0)
                    rc = 3;
                else if (ans_put_bits(h, dst, count, h->shift, 2) != 0)
                    rc = 3;
                else
                    h->lastShift = h->shift;
            }
            if (mode == 8) {
                if (ans_put_bits(h, dst, count, 8, 2) != 0)
                    rc = 3;
            } else if (ans_put_bits(h, dst, count, mode, 2) != 0)
                rc = 3;
            else if (ans_put_bits(h, dst, count, width, 3) != 0)
                rc = 3;
            else {
                switch (mode) {
                case 0:
                    for (i = 0; i < cnt; i++) {
                        d = buf[i] - offset;
                        if (d < 0) {
                            if (ans_put_bits(h, dst, count, ~d << 1 | 1, width + 1) != 0)
                                rc = 3;
                        } else {
                            if (ans_put_bits(h, dst, count, d << 1, width + 1) != 0)
                                rc = 3;
                        }
                    }
                    break;
                case 1:
                    for (i = 0; i < cnt; i++) {
                        d = buf[i] - buf[i - 1];
                        if (d < 0) {
                            if (ans_put_bits(h, dst, count, ~d << 1 | 1, width + 1) != 0)
                                rc = 3;
                        } else {
                            if (ans_put_bits(h, dst, count, d << 1, width + 1) != 0)
                                rc = 3;
                        }
                    }
                    break;
                case 2:
                    for (i = 0; i < cnt; i++) {
                        d = buf[i] - 2 * buf[i - 1] + buf[i - 2];
                        if (d < 0) {
                            if (ans_put_bits(h, dst, count, ~d << 1 | 1, width + 1) != 0)
                                rc = 3;
                        } else {
                            if (ans_put_bits(h, dst, count, d << 1, width + 1) != 0)
                                rc = 3;
                        }
                    }
                    break;
                case 3:
                    for (i = 0; i < cnt; i++) {
                        d = buf[i] - 3 * (buf[i - 1] - buf[i - 2]) - buf[i - 3];
                        if (d < 0) {
                            if (ans_put_bits(h, dst, count, ~d << 1 | 1, width + 1) != 0)
                                rc = 3;
                        } else {
                            if (ans_put_bits(h, dst, count, d << 1, width + 1) != 0)
                                rc = 3;
                        }
                    }
                    break;
                default:
                    rc = 3;
                    break;
                }
            }
            for (i = -h->history; i < 0; i++)
                buf[i] = buf[i + cnt];
        }
        if (allocated == 1) {
            if (out != 0)
                internStarRec_PAL_free(out);
        }
    }
    return rc;
}
