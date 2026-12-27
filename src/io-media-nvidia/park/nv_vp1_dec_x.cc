/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
void *hx_memset(void *d, int c, unsigned n) __asm__("memset");

extern const int hx_blk_x[16] __asm__("d_0837a4c4");
extern const int hx_blk_y[16] __asm__("d_0837a504");

union hd_s {
    short s;
};

struct hx_mb {
    unsigned short f0;
    unsigned short cbp4;
    unsigned char cbp8;
    unsigned char f5;
    unsigned char ac[2];
    unsigned char dc[2];
};

struct hx_pps {
    char pad[6];
    unsigned char f6;
    char pad7[0x138 - 7];
    int qp[3];
};

struct hx_ent {
    int m[20];
    int r0, r1;
    unsigned char f88;
    char pad89[3];
    int f92;
    int type;
    unsigned char f100, f101, f102, f103;
};

struct hx_slc {
    char coef4[16][32];
    char pad200[0x20];
    char coefc[8][32];
    short dc[8];
    char coef8[4][128];
    char pad530[0x5c0 - 0x530];
    hx_ent ent[16];
    char padc40[0xc80 - 0x5c0 - 16 * 104];
    unsigned char scale4[3][16];
    unsigned char scale8[64];
    unsigned busy;
    unsigned flags;
    char padcf8[0xe84 - 0xcf8];
    unsigned char refa[2][16];
    unsigned char refb[2][16];
    char padec4[0xed0 - 0xec4];
    int lossless;
    char paded4[0xf38 - 0xed4];
    int w;
    int h;
    int f40;
    int nent;
};

struct hx_xform {
    virtual void scan4(char *c, short *b, int ll);
    virtual void dequant4(short *b, int qp, unsigned char *s);
    virtual void idct4(short *b);
    virtual void scan8(char *c, short *b, int ll);
    virtual void dequant8(short *b, int qp, unsigned char *s);
    virtual void idct8(short *b);
    virtual void v6();
    virtual void v7();
    virtual void dequant_dc(short *b, int qp, int s);
    virtual void idct_dc(short *b);
};

struct hx_conv {
    virtual void put4(short *b, short *o, int n);
    virtual void put8(short *b, short *o, int n);
};

struct hx_slot {
    char pad[52];
    hx_conv *conv;
};

struct hx_ring {
    int base, id, wr, avail, cnt, f20, f24, pos, size;
};

struct hx_d1 {
    unsigned char fl, n, a, b;
    short w, h;
    unsigned char r[4];
    short mv[2];
    short f16;
    unsigned char f18, f19;
    short mv2[2];
    short f24, f26;
};

struct hx_d2 {
    unsigned char fl, n, a, b;
    short w, h;
    unsigned char r[4];
    short mv[2];
    short f16, f18;
    unsigned char f20, f21;
    short f22;
    short mv2[2];
    short f28, f30, f32, f34;
};

struct hx_vp1 {
    void *vptr;
    unsigned m4, m8;
    hx_ring ring[4];
    hx_mb *mb;
    hx_pps *pps;
    hx_slc *slc;
    hx_xform *xf;
    void *m172;
    int m176, m180, m184;
    char pad188[0x23c - 188];
    hx_slot slot;

    int get(int f, int n, int idx, unsigned char **pp, short **po) __asm__("FUN_082515e0");
    void dec_x() __asm__("FUN_082517a0");
};

void hx_vp1::dec_x()
{
    short b[16];
    short b8[64];
    unsigned char *p;
    short *o;
    unsigned char mask;
    int k;

    get(m184 ? ((slc->flags ^ 1) & 1) : 0, slc->nent, 0, &p, &o);
    hx_d1 *d0 = (hx_d1 *)p;
    hx_d1 *d = d0;
    for (k = 0; k < slc->nent; k++) {
        hx_ent *e = (hx_ent *)((char *)slc + k * 104);
        e = (hx_ent *)((char *)e + 0x5c0);
        d->fl = 1;
        if (m184) {
            if (pps->f6)
                d->fl = 0x11;
            if (slc->flags & 1)
                d->fl |= 0x20;
        }
        d->n = (slc->nent - k - 1) << 4;
        switch (e->type) {
        case 1:
            d->mv[0] = e->m[0];
            d->mv[1] = e->m[1];
            d->r[0] = slc->refa[0][e->r0];
            d->r[1] = slc->refb[0][e->r0];
            d->f16 = e->m[8];
            d->f18 = e->m[10];
            break;
        case 2:
            d->mv[0] = e->m[2];
            d->mv[1] = e->m[3];
            d->r[0] = slc->refa[1][e->r1];
            d->r[1] = slc->refb[1][e->r1];
            d->f16 = e->m[9];
            d->f18 = e->m[11];
            break;
        case 3:
            d->fl |= 4;
            d->mv[0] = e->m[0];
            d->mv[1] = e->m[1];
            d->mv2[0] = e->m[2];
            d->mv2[1] = e->m[3];
            d->r[0] = slc->refa[0][e->r0];
            d->r[1] = slc->refb[0][e->r0];
            d->r[2] = slc->refa[1][e->r1];
            d->r[3] = slc->refb[1][e->r1];
            d->f16 = e->m[8];
            d->f24 = e->m[9];
            d->f18 = e->m[10];
            d->f26 = e->m[11];
            break;
        }
        d->f19 = e->f88;
        d->w = slc->w;
        d->h = slc->h;
        d->a = e->f101 << 4 | e->f100;
        d->b = (e->f103 >> 1) << 4 | e->f102 >> 1;
        d++;
    }
    ring[0].cnt += slc->nent;
    ring[0].wr += slc->nent * 28;
    if (!(mb->f0 & 16)) {
        for (int i = 0; i < 4; i++) {
            if (mb->cbp4 & (15 << (i * 4))) {
                d0->n |= 1 << i;
                hx_memset(o, 0, 128);
                for (int j = i * 4; j < i * 4 + 4; j++) {
                    int x = hx_blk_x[j];
                    int y = hx_blk_y[j];
                    if ((mb->cbp4 >> j) & 1) {
                        xf->scan4(slc->coef4[j], b, slc->lossless != 0);
                        xf->dequant4(b, pps->qp[0], slc->scale4[0]);
                        xf->idct4(b);
                        { int o_ = (x & 7) + ((y & 7) << 3); slot.conv->put4(b, o + o_, 8); }
                    }
                }
                o += 64;
                ring[0].pos += 64;
            }
        }
    } else {
        d0->n |= mb->cbp8;
        for (int i = 0; i < 4; i++) {
            if ((mb->cbp8 >> i) & 1) {
                xf->scan8(slc->coef8[i], b8, slc->lossless != 0);
                xf->dequant8(b8, pps->qp[0], slc->scale8);
                xf->idct8(b8);
                slot.conv->put8(b8, o, 8);
                o += 64;
                ring[0].pos += 64;
            }
        }
    }

    get(m184 ? ((slc->flags ^ 1) & 1) : 0, slc->nent, 1, &p, &o);
    hx_d2 *q0 = (hx_d2 *)p;
    hx_d2 *q = q0;
    for (k = 0; k < slc->nent; k++) {
        hx_ent *e = (hx_ent *)((char *)slc + k * 104);
        q->fl = 3;
        e = (hx_ent *)((char *)e + 0x5c0);
        if (m184) {
            if (pps->f6)
                q->fl = 0x13;
            if (slc->flags & 1)
                q->fl |= 0x20;
        }
        q->n = (slc->nent - k - 1) << 4;
        q->f22 = e->f92;
        switch (e->type) {
        case 1:
            q->mv[0] = e->m[4];
            q->mv[1] = e->m[5];
            q->r[0] = slc->refa[0][e->r0];
            q->r[1] = slc->refb[0][e->r0];
            q->f16 = e->m[12];
            q->f20 = e->m[16];
            q->f18 = e->m[14];
            q->f21 = e->m[18];
            break;
        case 2:
            q->mv[0] = e->m[6];
            q->mv[1] = e->m[7];
            q->r[0] = slc->refa[1][e->r1];
            q->r[1] = slc->refb[1][e->r1];
            q->f16 = e->m[13];
            q->f20 = e->m[17];
            q->f18 = e->m[15];
            q->f21 = e->m[19];
            break;
        case 3:
            q->fl |= 4;
            q->mv[0] = e->m[4];
            q->mv[1] = e->m[5];
            q->mv2[0] = e->m[6];
            q->mv2[1] = e->m[7];
            q->r[0] = slc->refa[0][e->r0];
            q->r[1] = slc->refb[0][e->r0];
            q->r[2] = slc->refa[1][e->r1];
            q->r[3] = slc->refb[1][e->r1];
            q->f16 = e->m[12];
            q->f18 = e->m[14];
            q->f20 = e->m[16];
            q->f21 = e->m[18];
            q->f28 = e->m[13];
            q->f30 = e->m[15];
            q->f32 = e->m[17];
            q->f34 = e->m[19];
            break;
        }
        q->w = slc->w;
        q->h = slc->h;
        q->b = e->f101 << 4 | e->f100;
        q->a = (e->f103 >> 1) << 4 | e->f102 >> 1;
        q++;
    }
    ring[1].cnt += slc->nent;
    ring[1].wr += slc->nent * 36;
    hx_memset(o, 0, 256);
    mask = 0;
    for (int i = 0; i < 2; i++) {
        if (mb->dc[i]) {
            xf->idct_dc(slc->dc + i * 4);
            xf->dequant_dc(slc->dc + i * 4, pps->qp[1 + i], slc->scale4[1 + i][0]);
        } else {
            hd_s *z = (hd_s *)&slc->dc[i * 4];
            z[0].s = 0;
            z[1].s = 0;
            z[2].s = 0;
            z[3].s = 0;
        }
        for (int j = 0; j < 4; j++) {
            int x = (j & 1) * 4;
            int y = (j >> 1) * 4;
            int n_ = i * 4 + j;
            int ac = (mb->ac[i] >> j) & 1;
            if (ac || mb->dc[i]) {
                mask |= i + 1;
                if (ac) {
                    xf->scan4(slc->coefc[i * 4 + j], b, slc->lossless != 0);
                    xf->dequant4(b, pps->qp[1 + i], slc->scale4[1 + i]); 
                } else
                    hx_memset(b, 0, 32);
                b[0] = slc->dc[i * 4 + j];
                xf->idct4(b);
                { int o_ = y * 8 + x; slot.conv->put4(b, o + o_, 8); }
            }
        }
        if (mask & (i + 1)) {
            o += 64;
            ring[1].pos += 64;
        }
    }
    q0->n |= mask;
}
