/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ge_dblk;

static inline int ge_abs(int x)
{
    return x < 0 ? -x : x;
}

static inline int ge_clip3(int lo, int hi, int x)
{
    return x < lo ? lo : x > hi ? hi : x;
}

static inline int ge_clip1(int x)
{
    return ge_clip3(0, 255, x);
}

void ge_luma_h(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta) __asm__("FUN_081eeae0");
void ge_luma_h(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta)
{
    int p2, p1, p0, q0, q1, q2, ok, ap, aq, tc, delta;

    p2 = pix[1];
    p1 = pix[2];
    p0 = pix[3];
    q0 = pix[4];
    q1 = pix[5];
    q2 = pix[6];
    ok = 0;

    if (ge_abs(p0 - q0) < alpha && ge_abs(p1 - p0) < beta && ge_abs(q1 - q0) < beta)
        ok = 1;
    ap = ge_abs(p2 - p0) < beta;
    aq = ge_abs(q2 - q0) < beta;
    tc = tc0 + ap + aq;
    delta = ge_clip3(-tc, tc, (((q0 - p0) << 2) + (p1 - q1) + 4) >> 3);
    if (ok)
        pix[3] = ge_clip1(p0 + delta);
    if (ok)
        pix[4] = ge_clip1(q0 - delta);
    if (ap & ok)
        pix[2] = p1 + ge_clip3(-tc0, tc0, (p2 + ((p0 + q0 + 1) >> 1) - (p1 << 1)) >> 1);
    if (aq & ok)
        pix[5] = q1 + ge_clip3(-tc0, tc0, (q2 + ((p0 + q0 + 1) >> 1) - (q1 << 1)) >> 1);
}

void ge_luma_v(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta, int stride) __asm__("FUN_081eec60");
void ge_luma_v(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta, int stride)
{
    int ap, aq, p2, p1, p0, q0, q1, q2, ok, tc, delta;

    p2 = pix[stride];
    p1 = pix[2 * stride];
    p0 = pix[3 * stride];
    q0 = pix[4 * stride];
    q1 = pix[5 * stride];
    q2 = pix[6 * stride];
    ok = 0;

    if (ge_abs(p0 - q0) < alpha && ge_abs(p1 - p0) < beta && ge_abs(q1 - q0) < beta)
        ok = 1;
    ap = ge_abs(p2 - p0) < beta;
    aq = ge_abs(q2 - q0) < beta;
    tc = tc0 + ap + aq;
    delta = ge_clip3(-tc, tc, (((q0 - p0) << 2) + (p1 - q1) + 4) >> 3);
    if (ok)
        pix[3 * stride] = ge_clip1(p0 + delta);
    if (ok)
        pix[4 * stride] = ge_clip1(q0 - delta);
    if (ap & ok)
        pix[2 * stride] = p1 + ge_clip3(-tc0, tc0, (p2 + ((p0 + q0 + 1) >> 1) - (p1 << 1)) >> 1);
    if (aq & ok)
        pix[5 * stride] = q1 + ge_clip3(-tc0, tc0, (q2 + ((p0 + q0 + 1) >> 1) - (q1 << 1)) >> 1);
}
