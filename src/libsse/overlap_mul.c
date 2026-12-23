extern void vec_mul(float *dst, const float *a, const float *b, int n);
static void vec_mac(float *dst, const float *a, const float *b, int n);
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
void overlap_mul(int pos, int len, int fill, int step, int size, const float *win, const float *ring, float *dst)
{
    int i0, cnt;
    int rest;
    float *d;
    int step2;
    int i2;
    const int total = size + fill;

    i0 = pos + len - total;
    step2 = 2 * step;
    if (i0 < 0)
        i0 += total;
    d = dst + 1;
    if (size == step) {
        cnt = MIN(step, total - i0);
        rest = step - cnt;
        vec_mul(d, win, ring + i0, cnt);
        if (rest)
            vec_mul(d + cnt, win + cnt, ring, rest);
    } else if (size == step2) {
        int i1 = i0 + step;

        if (i1 >= total) {
            i1 -= total;
            cnt = total - i0;
        } else
            cnt = MIN(step, total - i1);
        rest = step - cnt;
        vec_mul(d, win, ring + i0, cnt);
        vec_mac(d, win + step, ring + i1, cnt);
        if (rest) {
            i0 += cnt;
            i1 += cnt;
            if (i0 == total)
                i0 = 0;
            else
                i1 = 0;
            d += cnt;
            win += cnt;
            vec_mul(d, win, ring + i0, rest);
            vec_mac(d, win + step, ring + i1, rest);
        }
    } else {
        int i1 = i0 + step;

        i2 = i1 + step;
        if (i1 >= total) {
            i1 -= total;
            i2 = i1 + step;
            cnt = total - i0;
        } else if (i2 >= total) {
            i2 -= total;
            cnt = total - i1;
        } else
            cnt = MIN(step, total - i2);
        rest = step - cnt;
        vec_mul(d, win, ring + i0, cnt);
        vec_mac(d, win + step, ring + i1, cnt);
        vec_mac(d, win + step2, ring + i2, cnt);
        if (rest) {
            i0 += cnt;
            i1 += cnt;
            i2 += cnt;
            if (i0 == total)
                i0 = 0;
            else if (i1 == total)
                i1 = 0;
            else
                i2 = 0;
            d += cnt;
            win += cnt;
            vec_mul(d, win, ring + i0, rest);
            vec_mac(d, win + step, ring + i1, rest);
            vec_mac(d, win + step2, ring + i2, rest);
        }
    }
    dst[0] = dst[step];
}
