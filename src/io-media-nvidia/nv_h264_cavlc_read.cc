/* asmtree-cflags: -gcc=q3.3 -O2 -frename-registers -fno-gcse -fomit-frame-pointer */
struct fz_rbits;

void fz_skip(fz_rbits *b, int n) __asm__("FUN_081dab00");
unsigned int fz_peek6(fz_rbits *b) __asm__("FUN_081dab60");
unsigned int fz_peek7(fz_rbits *b) __asm__("FUN_081daba0");
unsigned int fz_peek8(fz_rbits *b) __asm__("FUN_081dabe0");
unsigned int fz_peek9(fz_rbits *b) __asm__("FUN_081dac20");
unsigned int fz_peek10(fz_rbits *b) __asm__("FUN_081dac60");
unsigned int fz_peek14(fz_rbits *b) __asm__("FUN_081daca0");
unsigned int fz_peek16(fz_rbits *b) __asm__("FUN_081dace0");

struct fz_rvlc {
    unsigned char val;
    unsigned char len;
};

struct fz_rmbx {
    char pad0[16];
    unsigned char nc_c[8];
    unsigned char nc[16];
    char pad1[112 - 40];
};

struct fz_rctx {
    char pad0[0x3d0c];
    fz_rvlc ct0a[512];
    fz_rvlc ct0b[512];
    fz_rvlc ct1a[256];
    fz_rvlc ct1b[256];
    fz_rvlc ct2a[128];
    fz_rvlc ct2b[64];
    char pad1[0x4ef8 - 0x4a8c];
    fz_rmbx *mbs;
};

struct fz_rparser {
    char pad0[68];
    fz_rctx ctx;
    char pad1[0x7e0c - 68 - sizeof(fz_rctx)];
    char bits[12];

    fz_rbits *bs() { return (fz_rbits *)bits; }
    int ReadCt0() __asm__("FUN_081d63e0");
    int ReadCt1() __asm__("FUN_081d6480");
    int ReadCt2() __asm__("FUN_081d6520");
    int ReadCt3() __asm__("FUN_081d65c0");
    int PredNc(int blk) __asm__("FUN_081d6620");
    int PredNcChroma(int blk, int comp) __asm__("FUN_081d66a0");
};

void fz_nbr_luma(fz_rparser *p, int blk, int *mba, int *blka, int *mbb, int *blkb) __asm__("FUN_081d3760");
void fz_nbr_chroma(fz_rparser *p, int blk, int *mba, int *blka, int *mbb, int *blkb) __asm__("FUN_081d39e0");

int fz_rparser::ReadCt0()
{
    int val, len;
    unsigned v = fz_peek9(bs());
    if (v > 3) {
        fz_rctx *c = &ctx;
        val = c->ct0a[v].val;
        len = c->ct0a[v].len;
    } else {
        v = fz_peek16(bs());
        fz_rctx *c = &ctx;
        val = c->ct0b[v].val;
        len = c->ct0b[v].len;
    }
    if (len)
        fz_skip(bs(), len);
    return val;
}

int fz_rparser::ReadCt1()
{
    int val, len;
    unsigned v = fz_peek8(bs());
    if (v > 3) {
        fz_rctx *c = &ctx;
        val = c->ct1a[v].val;
        len = c->ct1a[v].len;
    } else {
        v = fz_peek14(bs());
        fz_rctx *c = &ctx;
        val = c->ct1b[v].val;
        len = c->ct1b[v].len;
    }
    if (len)
        fz_skip(bs(), len);
    return val;
}

int fz_rparser::ReadCt2()
{
    int val, len;
    unsigned v = fz_peek7(bs());
    if (v > 7) {
        fz_rctx *c = &ctx;
        val = c->ct2a[v].val;
        len = c->ct2a[v].len;
    } else {
        v = fz_peek10(bs());
        fz_rctx *c = &ctx;
        val = c->ct2b[v].val;
        len = c->ct2b[v].len;
    }
    if (len)
        fz_skip(bs(), len);
    return val;
}

int fz_rparser::ReadCt3()
{
    unsigned v = fz_peek6(bs());
    fz_skip(bs(), 6);
    if (v != 3)
        return v + 4;
    return 0;
}

int fz_rparser::PredNc(int blk)
{
    int mba, blka, mbb, blkb;
    fz_nbr_luma(this, blk, &mba, &blka, &mbb, &blkb);
    int n = 0;
    if (mba >= 0)
        n = ctx.mbs[mba].nc[blka];
    if (mbb >= 0)
        n += ctx.mbs[mbb].nc[blkb];
    if (mba >= 0 && mbb >= 0)
        n = (n + 1) >> 1;
    return n;
}

int fz_rparser::PredNcChroma(int blk, int comp)
{
    int mba, blka, mbb, blkb;
    fz_nbr_chroma(this, blk, &mba, &blka, &mbb, &blkb);
    int n = 0;
    if (mba >= 0)
        n = ctx.mbs[mba].nc_c[blka * 2 + comp];
    if (mbb >= 0)
        n += ctx.mbs[mbb].nc_c[blkb * 2 + comp];
    if (mba >= 0 && mbb >= 0)
        n = (n + 1) >> 1;
    return n;
}
