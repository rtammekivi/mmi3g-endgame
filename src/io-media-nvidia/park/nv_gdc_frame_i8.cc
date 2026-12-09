/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memset=0x08045954 */
void *hd_memset(void *d, int c, unsigned n) __asm__("memset");

typedef unsigned char nv_blk8[8];
void pred8(void *c, int mode, const unsigned char *s, int stride, nv_blk8 *d, int a, int b) __asm__("FUN_082870c0");
void predc(void *c, int mode, const unsigned char *s, int stride, nv_blk8 *d) __asm__("FUN_08286820");

struct hd_mb {
    unsigned short f0;
    unsigned short cbp4;
    unsigned char cbp8;
    unsigned char f5;
    unsigned char ac[2];
    unsigned char dc[2];
};

struct hd_pps {
    char pad[0x138];
    int qp;
    int qpc[2];
};

struct hd_slc {
    char coef4[16][32];
    char coef_dc[32];
    char coefc[8][32];
    short dc[2][4];
    char coef8[4][128];
    char pad530[0xc80 - 0x530];
    unsigned char scale4[3][16];
    unsigned char scale8[64];
    char padcf0[8];
    unsigned char *pl[3];
    char padd04[0xec4 - 0xd04];
    int ystride;
    int cstride;
    int fec;
    int lossless;
    int imode[16];
    int imode8[4];
    int m16;
    int mc;
    char padf2c[0xf38 - 0xf2c];
    int left;
    int top;
};

struct hd_xform {
    virtual void scan4(char *c, short *b, int ll);
    virtual void dequant4(short *b, int qp, unsigned char *s);
    virtual void idct4(short *b);
    virtual void scan8(char *c, short *b, int ll);
    virtual void dequant8(short *b, int qp, unsigned char *s);
    virtual void idct8(short *b);
    virtual void dequant_dc16(short *d, int qp, int s);
    virtual void idct_dc16(short *d);
    virtual void dequant_dc(short *b, int qp, int s);
    virtual void idct_dc(short *b);
};

struct hd_ctx {
    int n;
    void *buf;
    hd_mb *mb;
    hd_pps *pps;
    hd_slc *slc;
    void *f20;
    void *f24;
    hd_xform *xf;
};

struct hd_gdc {
    char pad[0x1b4];
    int nopred;
    char pad1b8[0x33c - 0x1b8];
    hd_ctx q;
};

void hd_frame_i8(hd_gdc *g) __asm__("FUN_08253c40");

static inline int hd_clip(int v)
{
    int m = 255;
    int r = 0;
    if (v >= 0) {
        r = v;
        if (v > m)
            { r = m; }
    }
    return r;
}

void hd_frame_i8(hd_gdc *g)
{
    nv_blk8 pc[8];
    nv_blk8 p[8];
    short b[16];
    short b8[64];
    int i, r, k, c;

    for (k = 0; k < 4; k++) {
        int x = (k & 1) * 8;
        int y = (k & 2) * 4;
        if (!g->nopred)
            { pred8(g, g->q.slc->imode8[k], g->q.slc->pl[0] + g->q.slc->ystride * y + x, g->q.slc->ystride, p,
                  (y == 0) & (g->q.slc->top == 0), (x == 0) & (g->q.slc->left == 0)); }
        if ((g->q.mb->cbp8 >> k) & 1) {
            g->q.xf->scan8(g->q.slc->coef8[k], b8, g->q.slc->lossless != 0);
            g->q.xf->dequant8(b8, g->q.pps->qp, g->q.slc->scale8);
        } else {
            hd_memset(b8, 0, sizeof b8);
        }
        g->q.xf->idct8(b8);
        for (r = 0; r < 8; r++)
            for (i = 0; i < 8; i++)
                { g->q.slc->pl[0][g->q.slc->ystride * (y + r) + x + i] = hd_clip(p[r][i] + b8[r * 8 + i]); }
    }
    for (c = 0; c < 2; c++) {
        if (!g->nopred)
            { predc(g, g->q.slc->mc, g->q.slc->pl[1 + c], g->q.slc->cstride, pc); }
        if (g->q.mb->dc[c]) {
            g->q.xf->idct_dc(g->q.slc->dc[c]);
            g->q.xf->dequant_dc(g->q.slc->dc[c], g->q.pps->qpc[c], g->q.slc->scale4[c + 1][0]);
        } else {
            short *z = g->q.slc->dc[c];
            z[0] = 0;
            z[1] = 0;
            z[3] = 0;
            z[2] = 0;
        }
        for (k = 0; k < 4; k++) {
            int y = (k >> 1) * 4;
            __asm__ ("" : "+r" (y));
            int x = (k & 1) * 4;
            if ((g->q.mb->ac[c] >> k) & 1) {
                g->q.xf->scan4(g->q.slc->coefc[c * 4 + k], b, g->q.slc->lossless != 0);
                g->q.xf->dequant4(b, g->q.pps->qpc[c], g->q.slc->scale4[c + 1]);
            } else {
                hd_memset(b, 0, sizeof b);
            }
            b[0] = *(g->q.slc->dc[c] + k);
            g->q.xf->idct4(b);
            for (r = 0; r < 4; r++)
                for (i = 0; i < 4; i++)
                    { g->q.slc->pl[1 + c][g->q.slc->cstride * (y + r) + x + i] =
                        hd_clip(b[r * 4 + i] + pc[y + r][x + i]); }
        }
    }
}
