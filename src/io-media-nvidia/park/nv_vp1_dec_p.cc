/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
void *hx_memset(void *d, int c, unsigned n) __asm__("memset");

struct hd_mb {
    unsigned short f0;
    unsigned short cbp4;
    unsigned char cbp8;
    unsigned char dc16;
    unsigned char ac[2];
    unsigned char dc[2];
};

struct hd_pps {
    char pad[6];
    unsigned char f6;
    char pad7[0x138 - 7];
    int qp[3];
};

union hd_s {
    short s;
};

struct hd_slice {
    char coef4[16][32];
    char coef_dc[32];
    char coef[8][32];
    short dc[8];
    char pad330[0xc80 - 0x330];
    unsigned char scale4[6][16];
    char padce0[0xcf4 - 0xce0];
    unsigned flags;
    char padcf8[0xed0 - 0xcf8];
    int lossless;
    char paded4[0xf24 - 0xed4];
    int qpy;
    int qpc;
    char padf2c[0xf38 - 0xf2c];
    int w;
    short h;
};

struct hd_ring {
    int base, id, wr, avail, cnt, f20, f24, pos, size;
};

class hd_xform {
public:
    virtual void scan4(char *c, short *b, int ll);
    virtual void dequant4(short *b, int qp, unsigned char *s);
    virtual void idct4(short *b);
    virtual void scan8(char *c, short *b, int ll);
    virtual void dequant8(short *b, int qp, unsigned char *s);
    virtual void idct8(short *b);
    virtual void dequant_dc16(short *d, int qp, int s);
    virtual void idct_dc16(short *d);
    virtual void dequant_dc(short *d, int qp, int s);
    virtual void idct_dc(short *d);
};

struct hd_cmd {
    virtual void put4(short *b, short *o, int stride);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void put(short *b, short *o, int stride);
};

struct ddsp_i {
    virtual void key();
    virtual ~ddsp_i() {}
};

struct CNvH264PredVP1 : ddsp_i {
    virtual void key2();
    unsigned m4, m8;
    hd_ring ring[4];
    hd_mb *mb;
    hd_pps *pps;
    hd_slice *slc;
    hd_xform *xf;
    void *m172;
    int m176, m180, m184;
    char pad188[0x25c - 188];
    int hist[5];
    hd_cmd *m270;

    int get(int f, int a, int idx, unsigned char **p, int *n) __asm__("FUN_082515e0");
    void dec_p() __asm__("FUN_08250600");
};

static inline int hd_failed(int r)
{
    return r < 0;
}

void CNvH264PredVP1::dec_p()
{
    unsigned char *p;
    int n;
    int i, k;
    if (hd_failed(get(m184 ? ((slc->flags ^ 1) & 1) : 0, 1, 2, &p, &n)))
        return;
    unsigned char *c = p;
    c[0] = 0;
    if (hist[0])
        c[0] = 8;
    c[1] = 2;
    c[2] = 0;
    c[3] = slc->qpy + 1;
    *(short *)(c + 4) = slc->w;
    *(short *)(c + 6) = slc->h;
    if (m184) {
        if (slc->flags & 1) {
            c[0] |= 32;
            if (hist[1] && hist[2])
                c[0] |= 64;
        } else if (hist[0] && hist[1])
            c[0] |= 64;
        if (pps->f6)
            c[0] |= 16;
        if (hist[4])
            c[0] |= 0x80;
    }
    unsigned char fl = c[0];
    ring[2].cnt++;
    ring[2].wr += 8;
    ring[2].pos += 0x100;
    short dc[16];
    short b[16];
    if (mb->dc16)
        xf->scan4(slc->coef_dc, dc, slc->lossless != 0);
    else
        __builtin_memset(dc, 0, sizeof dc);
    xf->idct_dc16(dc);
    xf->dequant_dc16(dc, pps->qp[0], slc->scale4[0][0]);
    for (i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            k = i * 4 + j;
            unsigned x = (((k & 4) >> 1) | (k & 1)) * 4;
            int y = (((k & 8) >> 2) | ((k & 2) >> 1)) * 4;
            if ((mb->cbp4 >> k) & 1) {
                xf->scan4(slc->coef4[k], b, slc->lossless != 0);
                xf->dequant4(b, pps->qp[0], slc->scale4[0]);
            } else {
                hx_memset(b, 0, sizeof b);
            }
            b[0] = dc[y + x / 4];
            xf->idct4(b);
            int o = y * 16 + x;
            m270->put4(b, (short *)n + o, 16);
        }
    }
    if (hd_failed(get(m184 ? ((slc->flags ^ 1) & 1) : 0, 1, 3, &p, &n)))
        return;
    ring[3].cnt++;
    unsigned char *d = p;
    ring[3].wr += 8;
    ring[3].pos += 0x80;
    *d++ = 2;
    *d++ = 0;
    *d++ = fl | 2;
    *d++ = slc->qpc + 1;
    *(short *)d = slc->w;
    d += 2;
    *(short *)d = slc->h;
    __asm__ volatile ("" : : "r" (d));
    for (int c = 0; c < 2; c++) {
        if (mb->dc[c]) {
            xf->idct_dc(&slc->dc[c * 4]);
            xf->dequant_dc(&slc->dc[c * 4], pps->qp[1 + c], slc->scale4[1 + c][0]);
            { int z_; __asm__ volatile ("" : "=z" (z_)); }
        } else {
            hd_s *z = (hd_s *)&slc->dc[c * 4];
            z[0].s = 0;
            z[1].s = 0;
            z[2].s = 0;
            z[3].s = 0;
        }
        for (k = 0; k < 4; k++) {
            int x = (k & 1) * 4;
            int y = (k >> 1) * 4;
            if ((mb->ac[c] >> k) & 1) {
                xf->scan4(slc->coef[c * 4 + k], b, slc->lossless != 0);
                xf->dequant4(b, pps->qp[1 + c], slc->scale4[1 + c]);
            } else {
                hx_memset(b, 0, sizeof b);
            }
            b[0] = slc->dc[c * 4 + k];
            xf->idct4(b);
            int o = (y * 8 + x) * 2 + c;
            m270->put(b, (short *)n + o, 16);
        }
    }
}
