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

void ge_chroma_h(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta) __asm__("FUN_081eee00");
void ge_chroma_h(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta)
{
    int p1 = pix[0];
    int p0 = pix[1];
    int q0 = pix[2];
    int q1 = pix[3];
    int ok = 0;

    if (ge_abs(p0 - q0) < alpha && ge_abs(p1 - p0) < beta && ge_abs(q1 - q0) < beta)
        ok = 1;
    int tc = tc0 + 1;
    int delta = ge_clip3(-tc, tc, (((q0 - p0) << 2) + (p1 - q1) + 4) >> 3);
    if (ok)
        pix[1] = ge_clip1(p0 + delta);
    if (ok)
        pix[2] = ge_clip1(q0 - delta);
}

void ge_chroma_v(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta, int stride) __asm__("FUN_081eeee0");
void ge_chroma_v(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta, int stride)
{
    int p1 = pix[0];
    int p0 = pix[stride];
    int q0 = pix[2 * stride];
    int q1 = pix[3 * stride];
    int ok = 0;

    if (ge_abs(p0 - q0) < alpha && ge_abs(p1 - p0) < beta && ge_abs(q1 - q0) < beta)
        ok = 1;
    int tc = tc0 + 1;
    int delta = ge_clip3(-tc, tc, (((q0 - p0) << 2) + (p1 - q1) + 4) >> 3);
    if (ok)
        pix[stride] = ge_clip1(p0 + delta);
    if (ok)
        pix[2 * stride] = ge_clip1(q0 - delta);
}
