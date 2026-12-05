/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
    int qp[3];
};

struct hd_slc {
    char pad0[0x220];
    char coef[8][32];
    short dc[8];
    char pad330[0xc80 - 0x330];
    unsigned char scale4[6][16];
    char padce0[0xed0 - 0xce0];
    int lossless;
};

class hd_xform {
public:
    virtual void scan4(char *c, short *b, int ll);
    virtual void dequant4(short *b, int qp, unsigned char *s);
    virtual void idct4(short *b);
    virtual void scan8(char *c, short *b, int ll);
    virtual void dequant8(short *b, int qp, unsigned char *s);
    virtual void idct8(short *b);
    virtual void v6();
    virtual void v7();
    virtual void dequant_dc(short *d, int qp, int s);
    virtual void idct_dc(short *d);
};

class hd_acc {
public:
    virtual void put4(short *b, short *o, int n);
    virtual void put8(short *b, short *o, int n);
};

union hd_s { short s; };

class hd_dxva2 {
public:
    virtual int v0();
    int f4, f8, f12, f16, f20, f24, f28;
    unsigned short cbf[3];
    int f40, f44, f48, f52, f56, f60;
    int f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104;
    hd_mb *mb;
    hd_pps *pps;
    hd_slc *slc;
    hd_xform *xf;
    int f124;
    hd_acc *acc;
    int tail(short *o) __asm__("FUN_0824fb20");
};

int hd_dxva2::tail(short *o)
{
    short b[16];
    int n = 0;
    for (int c = 0; c < 2; c++) {
        if (mb->dc[c]) {
            xf->idct_dc(&slc->dc[c * 4]);
            xf->dequant_dc(&slc->dc[c * 4], pps->qp[1 + c], slc->scale4[1 + c][0]);
        } else {
            hd_s *d = (hd_s *)&slc->dc[c * 4];
            d[0].s = 0;
            d[1].s = 0;
            d[2].s = 0;
            d[3].s = 0;
        }
        for (int i = 0; i < 4; i++) {
            if ((mb->ac[c] >> i) & 1) {
                xf->scan4(slc->coef[c * 4 + i], b, slc->lossless != 0);
                xf->dequant4(b, pps->qp[1 + c], slc->scale4[1 + c]);
            } else {
                __builtin_memset(b, 0, sizeof b);
            }
            b[0] = slc->dc[c * 4 + i];
            if (((mb->ac[c] >> i) & 1) || mb->dc[c]) {
                xf->idct4(b);
                acc->put4(b, o + n, 4);
                n += 16;
                cbf[1 + c] |= 1 << (3 - i);
            }
        }
    }
    return n;
}
