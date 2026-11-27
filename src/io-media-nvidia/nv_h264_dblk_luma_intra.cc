/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ge_dblk;

static inline int ge_abs(int x)
{
    return x < 0 ? -x : x;
}

void ge_luma_intra_h(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta) __asm__("FUN_081eefc0");
void ge_luma_intra_h(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta)
{
    int ap, aq, p3, p2, p1, p0, q0, q1, q2, q3, small;

    p3 = pix[0];
    p2 = pix[1];
    p1 = pix[2];
    p0 = pix[3];
    q0 = pix[4];
    q1 = pix[5];
    q2 = pix[6];
    q3 = pix[7];
    int ok = 0;
    if (ge_abs(p0 - q0) < alpha && ge_abs(p1 - p0) < beta && ge_abs(q1 - q0) < beta)
        ok = 1;
    small = ge_abs(p0 - q0) < (alpha >> 2) + 2;
    ap = ge_abs(p2 - p0) < beta;
    aq = ge_abs(q2 - q0) < beta;
    if (ok & small & ap) {
        pix[3] = (p2 + 2 * p1 + 2 * p0 + 2 * q0 + q1 + 4) >> 3;
        pix[2] = (p2 + p1 + p0 + q0 + 2) >> 2;
        pix[1] = (2 * p3 + 3 * p2 + p1 + p0 + q0 + 4) >> 3;
    } else if (ok) {
        pix[3] = (2 * p1 + p0 + q1 + 2) >> 2;
    }
    if (ok & small & aq) {
        pix[4] = (p1 + 2 * p0 + 2 * q0 + 2 * q1 + q2 + 4) >> 3;
        pix[5] = (p0 + q0 + q1 + q2 + 2) >> 2;
        pix[6] = (2 * q3 + 3 * q2 + q1 + q0 + p0 + 4) >> 3;
    } else if (ok) {
        pix[4] = (2 * q1 + q0 + p1 + 2) >> 2;
    }
}

void ge_luma_intra_v(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta, int stride) __asm__("FUN_081ef180");
void ge_luma_intra_v(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta, int stride)
{
    int ap, aq, p3, p2, p1, p0, q0, q1, q2, q3, small;

    p3 = pix[0];
    p2 = pix[stride];
    p1 = pix[2 * stride];
    p0 = pix[3 * stride];
    q0 = pix[4 * stride];
    q1 = pix[5 * stride];
    q2 = pix[6 * stride];
    q3 = pix[7 * stride];
    int ok = 0;
    if (ge_abs(p0 - q0) < alpha && ge_abs(p1 - p0) < beta && ge_abs(q1 - q0) < beta)
        ok = 1;
    small = ge_abs(p0 - q0) < (alpha >> 2) + 2;
    ap = ge_abs(p2 - p0) < beta;
    aq = ge_abs(q2 - q0) < beta;
    if (ok & small & ap) {
        pix[3 * stride] = (p2 + 2 * p1 + 2 * p0 + 2 * q0 + q1 + 4) >> 3;
        pix[2 * stride] = (p2 + p1 + p0 + q0 + 2) >> 2;
        pix[stride] = (2 * p3 + 3 * p2 + p1 + p0 + q0 + 4) >> 3;
    } else if (ok) {
        pix[3 * stride] = (2 * p1 + p0 + q1 + 2) >> 2;
    }
    if (ok & small & aq) {
        pix[4 * stride] = (p1 + 2 * p0 + 2 * q0 + 2 * q1 + q2 + 4) >> 3;
        pix[5 * stride] = (p0 + q0 + q1 + q2 + 2) >> 2;
        pix[6 * stride] = (2 * q3 + 3 * q2 + q1 + q0 + p0 + 4) >> 3;
    } else if (ok) {
        pix[4 * stride] = (2 * q1 + q0 + p1 + 2) >> 2;
    }
}
