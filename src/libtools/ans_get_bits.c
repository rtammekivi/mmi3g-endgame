typedef struct AnsReader {
    unsigned char *p;
    int w4[4];
    unsigned int bits;
    int nbits;
    int left;
    int w32[8];
    int w64[2];
    const unsigned int *mask;
    unsigned int state;
    int w80;
    int pending;
} AnsReader;

static inline void refill(AnsReader *h, int left)
{
    unsigned char *p = h->p;

    h->bits = p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
    h->p += 4;
    h->nbits = 32;
    left -= 4;
    h->left = left;
}

int ans_get_bits(AnsReader *h, int n, int *out) __asm__("FUN_000345f8");

int ans_get_bits(AnsReader *h, int n, int *out)
{
    int more = 1;
    int bit = 0;
    int rc = 0;
    int cnt = 0;
    int left;
    int acc;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 1;
    else {
        acc = *out;
        if (h->nbits == 0 && h->state <= 1) {
            h->state = 0;
            cnt = 1;
            left = h->left;
            if (left > 3) {
                refill(h, left);
            } else {
                h->state = 1;
                more = 0;
            }
        }
        if (more == 1) {
            if (h->state <= 2) {
                h->state = 0;
                acc = 0;
                while (bit < 1 && more == 1) {
                    h->nbits--;
                    if (h->bits & (1 << h->nbits)) {
                        acc--;
                        bit = 1;
                    } else {
                        cnt++;
                        if (h->nbits == 0) {
                            left = h->left;
                            if (left > 3) {
                                refill(h, left);
                                cnt = 0;
                            } else {
                                h->state = 2;
                                if (cnt <= 31) {
                                    h->nbits = cnt;
                                    more = 0;
                                } else {
                                    h->nbits = 1;
                                    h->pending = acc;
                                    more = 0;
                                }
                            }
                        }
                    }
                    acc++;
                }
            }
            while (n != 0 && more == 1) {
                int avail;

                if (h->pending > 0) {
                    acc += h->pending;
                    h->pending = 0;
                }
                avail = h->nbits;
                h->state = 0;
                if (avail >= n) {
                    int k = avail - n;

                    acc = acc << n | (h->bits >> k & h->mask[n]);
                    h->nbits = k;
                    n = 0;
                } else {
                    int old = acc;

                    acc = acc << avail | (h->bits & h->mask[avail]);
                    left = h->left;
                    if (left > 3) {
                        refill(h, left);
                        n -= avail;
                    } else {
                        h->state = 3;
                        more = 0;
                        acc = old;
                    }
                }
            }
        }
        *out = acc;
    }
    return rc;
}
