/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
class hd_dxva2;

struct hd_mb {
    unsigned short f0;
    unsigned short cbp4;
    unsigned char cbp8;
    unsigned short f6;
    unsigned short f8;
};

struct hd_ent {
    unsigned short a, pa, b, pb, c, pc, d, pd;
    char pad[96 - 16];
    int type;
    int pad2;
};

struct hd_pps {
    char pad[0x138];
    int qp;
};

struct hd_slc {
    char coef4[16][32];
    char pad200[0x330 - 0x200];
    char coef8[4][128];
    char pad530[0x5c0 - 0x530];
    hd_ent ent[16];
    char padc40[0xc80 - 0x5c0 - 16 * 104];
    char scale4[0x30];
    char scale8[0x220 - 0x30];
    char padea0[0xed0 - 0xea0];
    int lossless;
    char paded4[0xf44 - 0xed4];
    int nent;
};

class hd_xform {
public:
    virtual void scan4(char *c, short *b, int ll);
    virtual void dequant4(short *b, int qp, char *s);
    virtual void idct4(short *b);
    virtual void scan8(char *c, short *b, int ll);
    virtual void dequant8(short *b, int qp, char *s);
    virtual void idct8(short *b);
};

class hd_acc {
public:
    virtual void put4(short *b, short *o, int n);
    virtual void put8(short *b, short *o, int n);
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
    int resid4(short *o) __asm__("FUN_0824f5e0");
    int resid8(short *o) __asm__("FUN_0824f6e0");
    void build(short *o, int *len, unsigned char *w, int *hlen) __asm__("FUN_0824f7e0");
};

int hd_dxva2::resid4(short *o)
{
    short b[16];
    int n = 0;
    for (int i = 0; i < 16; i++) {
        if ((mb->cbp4 >> i) & 1) {
            xf->scan4(slc->coef4[i], b, slc->lossless != 0);
            xf->dequant4(b, pps->qp, slc->scale4);
            xf->idct4(b);
            acc->put4(b, o + n, 4);
            n += 16;
            cbf[0] |= 1 << (15 - i);
        }
    }
    n += tail(o + n);
    return n * 2;
}

int hd_dxva2::resid8(short *o)
{
    short b[64];
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if ((mb->cbp8 >> i) & 1) {
            xf->scan8(slc->coef8[i], b, slc->lossless != 0);
            xf->dequant8(b, pps->qp, slc->scale8);
            xf->idct8(b);
            acc->put8(b, o + n, 8);
            n += 64;
            cbf[0] |= 1 << (3 - i);
        }
    }
    n += tail(o + n);
    return n * 2;
}

void hd_dxva2::build(short *o, int *len, unsigned char *w, int *hlen)
{
    int n = 0;
    int t = 0;
    int cnt = 0;
    for (int j = 0; j < slc->nent; j++) {
        hd_ent *e = &slc->ent[j];
        switch (e->type) {
        case 1:
            *w++ = e->a;
            *w++ = e->a >> 8;
            *w++ = e->b;
            *w++ = e->b >> 8;
            cnt++;
            break;
        case 2:
            *w++ = e->c;
            *w++ = e->c >> 8;
            *w++ = e->d;
            *w++ = e->d >> 8;
            cnt++;
            break;
        case 3:
            *w++ = e->a;
            *w++ = e->a >> 8;
            *w++ = e->b;
            *w++ = e->b >> 8;
            *w++ = e->c;
            *w++ = e->c >> 8;
            *w++ = e->d;
            *w++ = e->d >> 8;
            cnt += 2;
            break;
        }
    }
    *hlen = cnt * 4;
    if (!(mb->f0 & 16)) {
        short b[16];
        short *p = o + n;
        for (int i = 0; i < 16; i++) {
            if ((mb->cbp4 >> i) & 1) {
                n += 16;
                xf->scan4(slc->coef4[i], b, slc->lossless != 0);
                xf->dequant4(b, pps->qp, slc->scale4);
                xf->idct4(b);
                acc->put4(b, p, 4);
                p += 16;
                cbf[0] |= 1 << (15 - i);
            }
        }
    } else {
        short b[64];
        for (int i = 0; i < 4; i++) {
            if ((mb->cbp8 >> i) & 1) {
                xf->scan8(slc->coef8[i], b, slc->lossless != 0);
                xf->dequant8(b, pps->qp, slc->scale8);
                xf->idct8(b);
                acc->put8(b, o + n, 8);
                n += 64;
                cbf[0] |= 1 << (3 - i);
            }
        }
    }
    if (mb->f8 || mb->f6)
        t = tail(o + n);
    n += t;
    *len = n * 2;
}
