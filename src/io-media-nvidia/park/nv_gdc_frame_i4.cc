/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
void *hd_memset(void *d, int c, unsigned n) __asm__("memset");

extern const int hd_blk_x[16] __asm__("d_0837a544");
extern const int hd_blk_y[16] __asm__("d_0837a584");

typedef unsigned char nv_blk4[4];
typedef unsigned char nv_blk8[8];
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
    char padf14[0xf24 - 0xf14];
    int m16;
    int mc;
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
    char pad[0xb4];
    void (hd_gdc::*ops[30])(unsigned char *d, int stride, nv_blk4 *p);
    char pad1a4[0x1b4 - 0x1a4];
    int nopred;
    char pad1b8[0x33c - 0x1b8];
    hd_ctx q;
};

void hd_frame_i4(hd_gdc *g) __asm__("FUN_08253500");

static inline int hd_clip(int v)
{
    int m = 255;
    int r = 0;
    if (v >= 0) {
        r = v;
        if (v > m)
            r = m;
    }
    return r;
}

static inline void hd_add4(unsigned char *d, int stride, const nv_blk4 *p, const short *b)
{
    d[0] = hd_clip(p[0][0] + b[0]);
    d[1] = hd_clip(p[0][1] + b[1]);
    d[2] = hd_clip(p[0][2] + b[2]);
    d[3] = hd_clip(p[0][3] + b[3]);
    d += stride;
    d[0] = hd_clip(p[1][0] + b[4]);
    d[1] = hd_clip(p[1][1] + b[5]);
    d[2] = hd_clip(p[1][2] + b[6]);
    d[3] = hd_clip(p[1][3] + b[7]);
    d += stride;
    d[0] = hd_clip(p[2][0] + b[8]);
    d[1] = hd_clip(p[2][1] + b[9]);
    d[2] = hd_clip(p[2][2] + b[10]);
    d[3] = hd_clip(p[2][3] + b[11]);
    d += stride;
    d[0] = hd_clip(p[3][0] + b[12]);
    d[1] = hd_clip(p[3][1] + b[13]);
    d[2] = hd_clip(p[3][2] + b[14]);
    d[3] = hd_clip(p[3][3] + b[15]);
}

void hd_frame_i4(hd_gdc *g)
{
    nv_blk4 p[4];
    nv_blk8 pc[8];
    short b[16];
    int i, r, c, k;

    for (k = 0; k < 16; k++) {
        int x = hd_blk_x[k];
        int y = hd_blk_y[k];
        if (!g->nopred && g->q.slc->imode[k] <= 13)
            (g->*g->ops[16 + g->q.slc->imode[k]])(g->q.slc->pl[0] + (g->q.slc->ystride * y + x), g->q.slc->ystride, p);
        if ((g->q.mb->cbp4 >> k) & 1) {
            g->q.xf->scan4(g->q.slc->coef4[k], b, g->q.slc->lossless != 0);
            g->q.xf->dequant4(b, g->q.pps->qp, g->q.slc->scale4[0]);
        } else {
            hd_memset(b, 0, sizeof b);
        }
        g->q.xf->idct4(b);
        hd_add4(g->q.slc->pl[0] + (g->q.slc->ystride * y + x), g->q.slc->ystride, p, b);
    }
    for (c = 0; c < 2; c++) {
        if (!g->nopred)
            predc(g, g->q.slc->mc, g->q.slc->pl[1 + c], g->q.slc->cstride, pc);
        if (g->q.mb->dc[c]) {
            g->q.xf->idct_dc(g->q.slc->dc[c]);
            g->q.xf->dequant_dc(g->q.slc->dc[c], g->q.pps->qpc[c], g->q.slc->scale4[c + 1][0]);
        } else {
            short *z = g->q.slc->dc[c];
            z[0] = 0;
            z[1] = 0;
            z[2] = 0;
            z[3] = 0;
        }
        for (k = 0; k < 4; k++) {
            int x = (k & 1) * 4;
            int y = (k >> 1) * 4;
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
                    g->q.slc->pl[1 + c][g->q.slc->cstride * (y + r) + x + i] =
                        hd_clip(pc[y + r][x + i] + b[r * 4 + i]);
        }
    }
}
