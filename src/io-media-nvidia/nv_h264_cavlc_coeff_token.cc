/* asmtree-cflags: -gcc=q3.3 -O2 -frename-registers -fno-gcse -fomit-frame-pointer */
struct fz_tbits;

void fz_skip(fz_tbits *b, int n) __asm__("FUN_081dab00");
unsigned int fz_peek6(fz_tbits *b) __asm__("FUN_081dab60");
unsigned int fz_peek8(fz_tbits *b) __asm__("FUN_081dabe0");

struct fz_tvlc {
    unsigned char val;
    unsigned char len;
};

struct fz_tmbx {
    char pad0[16];
    unsigned char nc_c[8];
    unsigned char nc[16];
};

struct fz_tctx {
    char pad0[0x68];
    fz_tmbx *cur;
    char pad6c[0x4a8c - 0x6c];
    fz_tvlc cdc_a[64];
    fz_tvlc cdc_b[256];
};

struct fz_tparser {
    char pad0[68];
    fz_tctx ctx;
};

static inline fz_tbits *fz_bs(fz_tparser *p)
{
    return (fz_tbits *)((char *)p + 0x7e0c);
}

static inline fz_tmbx *fz_cur(fz_tparser *p, int off)
{
    return *(fz_tmbx **)((char *)p + off);
}

int fz_ct0(fz_tparser *p) __asm__("FUN_081d63e0");
int fz_ct1(fz_tparser *p) __asm__("FUN_081d6480");
int fz_ct2(fz_tparser *p) __asm__("FUN_081d6520");
int fz_ct3(fz_tparser *p) __asm__("FUN_081d65c0");
int fz_pred_nc(fz_tparser *p, int blk) __asm__("FUN_081d6620");
int fz_pred_nc_chroma(fz_tparser *p, int blk, int comp) __asm__("FUN_081d66a0");

int fz_token(fz_tparser *p, int type, int blk, int comp) __asm__("FUN_081d6100");
int fz_token_luma_dc(fz_tparser *p) __asm__("FUN_081d6180");
int fz_token_luma(fz_tparser *p, int blk) __asm__("FUN_081d6200");
int fz_token_chroma_dc(fz_tparser *p) __asm__("FUN_081d62a0");
int fz_token_chroma_ac(fz_tparser *p, int blk, int comp) __asm__("FUN_081d6340");

static inline __attribute__((always_inline)) int fz_read_ct(fz_tparser *p, int nc)
{
    int t;
    if (nc < 2)
        t = fz_ct0(p);
    else if (nc < 4)
        t = fz_ct1(p);
    else if (nc < 8)
        t = fz_ct2(p);
    else
        t = fz_ct3(p);
    return t;
}

int fz_token(fz_tparser *p, int type, int blk, int comp)
{
    switch (type) {
    case 0:
        return fz_token_luma_dc(p);
    case 3:
        return fz_token_chroma_dc(p);
    default:
        return fz_token_luma(p, blk);
    case 4:
        return fz_token_chroma_ac(p, blk, comp);
    }
}

int fz_token_luma_dc(fz_tparser *p)
{
    int nc = fz_pred_nc(p, 0);
    return fz_read_ct(p, nc);
}

int fz_token_luma(fz_tparser *const p, int blk)
{
    int nc = fz_pred_nc(p, blk);
    int t = fz_read_ct(p, nc);
    fz_cur(p, 0xac)->nc[blk] = (unsigned int)t >> 2;
    return t;
}

int fz_token_chroma_dc(fz_tparser *p)
{
    int val, len;
    unsigned v = fz_peek6(fz_bs(p));
    if (v > 1) {
        fz_tctx *c = &p->ctx;
        val = c->cdc_a[v].val;
        len = c->cdc_a[v].len;
    } else {
        v = fz_peek8(fz_bs(p));
        fz_tctx *c = &p->ctx;
        val = c->cdc_b[v].val;
        len = c->cdc_b[v].len;
    }
    if (len)
        fz_skip(fz_bs(p), len);
    return val;
}

int fz_token_chroma_ac(fz_tparser *const p, int blk, int comp)
{
    int nc = fz_pred_nc_chroma(p, blk, comp);
    int t = fz_read_ct(p, nc);
    fz_cur(p, 0xac)->nc_c[blk * 2 + comp] = (unsigned int)t >> 2;
    return t;
}
