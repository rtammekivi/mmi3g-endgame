/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ge_dblk;

static inline int ge_abs(int x)
{
    return x < 0 ? -x : x;
}

void ge_chroma_intra_h(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta) __asm__("FUN_081ef340");
void ge_chroma_intra_h(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta)
{
    int p1 = pix[0];
    int p0 = pix[1];
    int q0 = pix[2];
    int q1 = pix[3];

    if (ge_abs(p0 - q0) < alpha && ge_abs(p1 - p0) < beta && ge_abs(q1 - q0) < beta) {
        pix[1] = (2 * p1 + p0 + q1 + 2) >> 2;
        pix[2] = (2 * q1 + q0 + p1 + 2) >> 2;
    }
}

void ge_chroma_intra_v(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta, int stride) __asm__("FUN_081ef3c0");
void ge_chroma_intra_v(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta, int stride)
{
    int p1 = pix[0];
    int p0 = pix[stride];
    int q0 = pix[2 * stride];
    int q1 = pix[3 * stride];

    if (ge_abs(p0 - q0) < alpha && ge_abs(p1 - p0) < beta && ge_abs(q1 - q0) < beta) {
        pix[stride] = (2 * p1 + p0 + q1 + 2) >> 2;
        pix[2 * stride] = (2 * q1 + q0 + p1 + 2) >> 2;
    }
}
