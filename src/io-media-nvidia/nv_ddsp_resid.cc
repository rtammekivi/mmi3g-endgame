/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
void *hx_memset(void *d, int c, unsigned n) __asm__("memset");

struct hf_mb {
    unsigned short f0;
    unsigned short cbp4;
    unsigned char cbp8;
    unsigned char f5;
    unsigned char ac[2];
    unsigned char dc[2];
};

struct hf_pps {
    char pad[0x138];
    int qp[3];
};

struct hf_slc {
    char coef4[16][32];
    char coef_dc[32];
    char coefc[2][4][32];
    short dc[2][4];
    char coef8[4][128];
    char pad530[0xc80 - 0x530];
    unsigned char scale4[3][16];
    unsigned char scale8[0x220 - 0x30];
    char padea0[0xed0 - 0xea0];
    int lossless;
};

struct hf_xform {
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

struct hf_ddsp_ent {
    short y[256];
    short c[2][64];
    hf_mb *flags;
    hf_pps *b;
    hf_slc *ctx;
};

struct hf_ddsp {
    int vptr;
    int busy;
    int busy2;
    char pad0[0x33c - 12];
    int count;
    hf_ddsp_ent *ents;
    hf_mb *flags;
    hf_pps *b;
    hf_slc *ctx;
    int f350;
    int f354;
    hf_xform *xf;

    void resid() __asm__("FUN_082555a0");
};

void hf_ddsp::resid()
{
    short *o = ents[count].y;
    if (!(flags->f0 & 16)) {
        for (int i = 0; i < 16; i++) {
            if ((flags->cbp4 >> i) & 1) {
                xf->scan4(ctx->coef4[i], o, ctx->lossless != 0);
                xf->dequant4(o, b->qp[0], ctx->scale4[0]);
                xf->idct4(o);
            }
            o += 16;
        }
    } else {
        for (int i = 0; i < 4; i++) {
            if ((flags->cbp8 >> i) & 1)
                xf->scan8(ctx->coef8[i], o, ctx->lossless != 0);
            else
                hx_memset(o, 0, 128);
            xf->dequant8(o, b->qp[0], ctx->scale8);
            xf->idct8(o);
            o += 64;
        }
    }
    o = ents[count].c[0];
    if (flags->dc[0]) {
        xf->idct_dc(ctx->dc[0]);
        xf->dequant_dc(ctx->dc[0], b->qp[1], ctx->scale4[1][0]);
    } else {
        __builtin_memset(ctx->dc[0], 0, sizeof ctx->dc[0]);
    }
    for (int i = 0; i < 4; i++) {
        if (((flags->ac[0] >> i) & 1) || flags->dc[0]) {
            if ((flags->ac[0] >> i) & 1) {
                xf->scan4(ctx->coefc[0][i], o, ctx->lossless != 0);
                xf->dequant4(o, b->qp[1], ctx->scale4[1]);
            } else
                hx_memset(o, 0, 32);
            o[0] = ctx->dc[0][i];
            xf->idct4(o);
        }
        o += 16;
    }
    o = ents[count].c[1];
    if (flags->dc[1]) {
        xf->idct_dc(ctx->dc[1]);
        xf->dequant_dc(ctx->dc[1], b->qp[2], ctx->scale4[2][0]);
    } else {
        __builtin_memset(ctx->dc[1], 0, sizeof ctx->dc[1]);
    }
    for (int i = 0; i < 4; i++) {
        if ((flags->ac[1] >> i) & 1) {
            xf->scan4(ctx->coefc[1][i], o, ctx->lossless != 0);
            xf->dequant4(o, b->qp[2], ctx->scale4[2]);
        } else {
            hx_memset(o, 0, 32);
        }
        o[0] = ctx->dc[1][i];
        xf->idct4(o);
        o += 16;
    }
}
