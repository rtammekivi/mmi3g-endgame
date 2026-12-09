/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
void *hx_memset(void *d, int c, unsigned n) __asm__("memset");

struct hd_mbc {
    unsigned char idx;
    unsigned short type : 5;
    unsigned short intra : 1;
    unsigned short field : 1;
    unsigned short t8x8 : 1;
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char b3 : 1;
    unsigned char b4 : 4;
    unsigned char h;
    unsigned short w4;
    unsigned short cbf[3];
    unsigned char qp[3];
    unsigned char n;
    unsigned int f16;
    union {
        struct {
            unsigned short pm[4];
            unsigned char cpm : 2;
            unsigned char qpi : 5;
            unsigned char r7 : 1;
            unsigned char pad29[3];
        } i;
        struct {
            unsigned char sub;
            unsigned char ref;
            unsigned short w22;
            unsigned char ri[8];
        } p;
    };
} __attribute__((packed));

struct hd_mb {
    unsigned short f0;
};

struct hd_x {
    int f0, f4, f8;
};

struct hd_mbi {
    int f0;
    short type;
    unsigned char field;
    char pad7[0x138 - 7];
    int qp[3];

    int ri[8];
};

struct hd_sub {
    char pad[96];
    int ref;
    unsigned int shape;
};

struct hd_slc {
    char pad0[0x5c0];
    hd_sub sub[16];
    unsigned char pm4[4][4];
    unsigned char pm8[4];
    char padc54[0xc7c - 0xc54];
    unsigned char cpm;
    char padc7d[0xcf4 - 0xc7d];
    int fcf4;
    char padcf8[0xf24 - 0xcf8];
    int pm16;
    int padf28;
    int qp;
};

class hd_dxva2 {
public:
    virtual int v0();
    int f4, f8, f12, f16, f20, f24, f28;
    short cbf[3];
    int f40, f44, f48;
    unsigned f52;
    int f56, f60;
    int f64, f68, f72, f76, f80, f84;
    unsigned f88;
    int f92, f96;
    unsigned f100;
    int f104;
    hd_mb *mb;
    hd_mbi *pps;
    hd_slc *slc;

    void mbs(hd_x *x, hd_mbc *c, unsigned n, unsigned h) __asm__("FUN_0824ecc0");
};

void hd_dxva2::mbs(hd_x *x, hd_mbc *c, unsigned n, unsigned h)
{
    f44++;
    if (f64 == 0)
        f40 = slc->fcf4;
    f64 += 32;
    hx_memset(c, 0, 32);
    if (pps->type >= 65 && pps->type <= 86) {
        c->type = pps->type;
    } else if (pps->type >= 0 && pps->type <= 25) {
        c->type = pps->type;
        if (pps->type == 0 && x->f8 == 4)
            c->type = 26;
    } else {
        switch (pps->type) {
        case -2:
            c->type = 22;
            break;
        case -1:
            c->type = 1;
            break;
        case 0:
            if (x->f8 == 4)
                c->type = 26;
            break;
        case 32:
            c->type = 1;
            break;
        case 33:
            c->type = 4;
            break;
        case 34:
            c->type = 5;
            break;
        case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44:
        case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 53: case 54:
        case 55: case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64:
            c->type = 22;
            break;
        }
    }
    c->idx = f52 / sizeof(char[0x360]) - 1;
    c->intra = (mb->f0 >> 8) & 1;
    c->field = pps->field & 1;
    c->t8x8 = (mb->f0 >> 4) & 1;
    c->b0 = 1;
    c->b3 = 0;
    c->b2 = 0;
    c->b1 = 0;
    c->w4 = slc->fcf4;
    c->h = h >> 2;
    c->cbf[0] = cbf[0];
    c->cbf[1] = cbf[1];
    c->cbf[2] = cbf[2];
    c->qp[0] = pps->type == 25 ? 0 : pps->qp[0];
    c->qp[1] = pps->type == 25 ? 0 : pps->qp[1];
    c->qp[2] = pps->type == 25 ? 0 : pps->qp[2];
    c->n = (n + 15) >> 4;
    c->f16 = f88 >> 2;
    if (c->intra) {
        if (__builtin_expect(!!(!c->type), 1)) {
          if (c->t8x8) {
            c->i.pm[0] = (slc->pm8[0] & 15) | (slc->pm8[1] & 15) << 4 | (slc->pm8[2] & 15) << 8 | (slc->pm8[3] & 15) << 12;
        } else {
            for (int j = 0; j < 4; j++)
                for (int k = 0; k < 4; k++)
                    c->i.pm[j] |= (slc->pm4[j][k] & 15) << (k * 4);
          }
        } else {
            if (slc->pm16 > 3)
                c->i.pm[0] = 2;
            else
                c->i.pm[0] = slc->pm16;
        }
        c->i.cpm = slc->cpm;
        c->i.qpi = slc->qp;
    } else {
        c->p.w22 = f100 >> 2;
        if (c->type == 22) {
            int s = 0;
            for (int j = 0; j < 4; j++) {
                hd_sub *sp = &slc->sub[s];
                unsigned v = sp->shape & 0xffff0000;
                c->p.ref |= (sp->ref - 1) << (j * 2);
                if (v == 0x08080000) {
                    s += 1;
                } else if (v == 0x04080000) {
                    c->p.sub |= 1 << (j * 2);
                    s += 2;
                } else if (v == 0x08040000) {
                    c->p.sub |= 2 << (j * 2);
                    s += 2;
                } else if (v == 0x04040000) {
                    c->p.sub |= 3 << (j * 2);
                    s += 4;
                }
            }
        }
        c->p.ri[0] = pps->ri[0];
        c->p.ri[1] = pps->ri[1];
        c->p.ri[2] = pps->ri[2];
        c->p.ri[3] = pps->ri[3];
        c->p.ri[4] = pps->ri[4];
        c->p.ri[5] = pps->ri[5];
        c->p.ri[6] = pps->ri[6];
        c->p.ri[7] = pps->ri[7];
    }
}
