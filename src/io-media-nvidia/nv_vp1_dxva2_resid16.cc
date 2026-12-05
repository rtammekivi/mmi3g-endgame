/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hd_mb {
    unsigned short f0;
    unsigned short cbp4;
    unsigned char cbp8;
    unsigned char dc16;
};

struct hd_pps {
    char pad[0x138];
    int qp;
};

struct hd_slc {
    char coef4[16][32];
    char coef_dc[32];
    char pad220[0xc80 - 0x220];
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
    virtual void dequant_dc16(short *d, int qp, int s);
    virtual void idct_dc16(short *d);
};

class hd_acc {
public:
    virtual void put4(short *b, short *o, int n);
};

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
    int resid16(short *o) __asm__("FUN_0824f3a0");
};

int hd_dxva2::resid16(short *o)
{
    short dc[16];
    short b[16];
    int n = 0;
    if (mb->dc16) {
        xf->scan4(slc->coef_dc, dc, slc->lossless != 0);
        xf->idct_dc16(dc);
        xf->dequant_dc16(dc, pps->qp, slc->scale4[0][0]);
    } else {
        __builtin_memset(dc, 0, sizeof dc);
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            int k = i * 4 + j;
            int x = (((k & 4) >> 1) | (k & 1)) * 4;
            int y = (((k & 8) >> 2) | ((k & 2) >> 1)) * 4;
            if ((mb->cbp4 >> k) & 1) {
                xf->scan4(slc->coef4[k], b, slc->lossless != 0);
                xf->dequant4(b, pps->qp, slc->scale4[0]);
            } else {
                __builtin_memset(b, 0, sizeof b);
            }
            b[0] = dc[y + x / 4];
            if (((mb->cbp4 >> k) & 1) || mb->dc16) {
                xf->idct4(b);
                acc->put4(b, o + n, 4);
                n += 16;
                cbf[0] |= 1 << (15 - k);
            }
        }
    }
    n += tail(o + n);
    return n * 2;
}
