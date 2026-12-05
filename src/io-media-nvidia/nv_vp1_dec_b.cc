/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
void *hx_memset(void *d, int c, unsigned n) __asm__("memset");

extern const int hx_blk_x[16] __asm__("d_0837a4c4");
extern const int hx_blk_y[16] __asm__("d_0837a504");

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
    int bqp[16];
    char padf14[0xf24 - 0xf14];
    int qpy;
    int qpc;
    char padf2c[0xf38 - 0xf2c];
    int w;
    short h;
};

struct hd_ring {
    long base, id, wr, avail, cnt, f20, f24, pos, size;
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
    void dec_b() __asm__("FUN_08250b80");
};

void CNvH264PredVP1::dec_b()
{
    unsigned char *p;
    int n;
    int fl;
    int k;
    short b[16];
    get(m184 ? ((slc->flags ^ 1) & 1) : 0, 16, 2, &p, &n);
    unsigned char *c = p;
    fl = 0;
    if (hist[0])
        fl = 8;
    if (m184) {
        if (slc->flags & 1) {
            fl |= 32;
            if (hist[1] && hist[2])
                fl |= 64;
        } else if (hist[0] && hist[1])
            fl |= 64;
        if (pps->f6)
            fl |= 16;
        if (hist[4])
            fl |= 0x80;
    }
    for (k = 0; k < 16; k++) {
        int x = hx_blk_x[k];
        int y = hx_blk_y[k];
        c[0] = fl;
        c[1] = ((15 - k) << 4) | 4;
        c[2] = (y << 4) | x;
        c[3] = slc->bqp[k] + 1;
        *(short *)(c + 4) = slc->w;
        *(short *)(c + 6) = slc->h;
        if ((mb->cbp4 >> k) & 1) {
            xf->scan4(slc->coef4[k], b, slc->lossless != 0);
            xf->dequant4(b, pps->qp[0], slc->scale4[0]);
        } else {
            hx_memset(b, 0, sizeof b);
        }
        xf->idct4(b);
        m270->put4(b, &((short *)n)[(y << 4) + x], 16);
        c += 8;
    }
    ring[2].cnt += 16;
    ring[2].wr += 0x80;
    ring[2].pos += 0x100;
    get(m184 ? ((slc->flags ^ 1) & 1) : 0, 1, 3, &p, &n);
    unsigned char *d = p;
    ring[3].cnt++;
    ring[3].wr += 8;
    ring[3].pos += 0x80;
    *d++ = fl | 2;
    *d++ = 4;
    *d++ = 0;
    *d++ = slc->qpc + 1;
    *(short *)d = slc->w;
    d += 2;
    *(short *)d = slc->h;
    for (int c = 0; c < 2; c++) {
        if (mb->dc[c]) {
            xf->idct_dc(&slc->dc[c * 4]);
            xf->dequant_dc(&slc->dc[c * 4], pps->qp[1 + c], slc->scale4[1 + c][0]);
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
