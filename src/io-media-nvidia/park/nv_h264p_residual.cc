/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_parser;

int fy_part_pred(unsigned int t, int i) __asm__("FUN_0824d940");
int fy_residual(fy_parser *p, short *coef, int max, int cat, int blk, int comp) __asm__("FUN_081d2ec0");

struct fy_mb {
    char pad0[4];
    short type;
    char pad6[0x1c4 - 6];
};

struct fy_flags {
    unsigned short flags;
    unsigned short nz4;
    unsigned char nz8;
    unsigned char dc;
    unsigned char cac[2];
    unsigned char cdc[2];
};

struct fy_res {
    short coef4[16][16];
    short dc[16];
    short cac[2][4][16];
    short cdc[2][4];
    short coef8[4][64];
    char pad530[0xf4c - 0x530];
    short cbp;
    char padf4e[0xf64 - 0xf4e];
};

struct fy_sub {
    int x0;
    fy_flags *flags;
    fy_flags *cur_flags;
    fy_mb *mbs;
    fy_mb *cur;
    fy_res *res;
    fy_res *cur_res;
    int Type() { return cur->type; }
    int T8() { return cur_flags->flags & 16; }
    fy_flags *Flags() { return cur_flags; }
    fy_res *Res() { return cur_res; }
};

struct fy_sps {
    char pad0[32];
    int chroma;
};

struct fy_pps {
    int x0;
    int x4;
    int cabac;
};

struct fy_ctx {
    char pad0[64];
    fy_sub sub;
    char pad5c[0x4ef0 - 0x5c];
    int cbp;
    int cbp_c;
    char pad4ef8[0x7114 - 0x4ef8];
    fy_sps *sps;
    fy_pps *pps;
    int Type() { return sub.cur->type; }
    int T8() { return sub.cur_flags->flags & 16; }
    fy_flags *Flags() { return sub.cur_flags; }
    fy_res *Res() { return sub.cur_res; }
    int Cabac() { return pps->cabac; }
    int Cbp() { return cbp; }
    int CbpC() { return cbp_c; }
    int Chroma() { return sps->chroma; }
    fy_sub *Sub() { return &sub; }
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

void fy_residual_cavlc(fy_parser *p) __asm__("FUN_081d2b00");

void fy_residual_cavlc(fy_parser *p)
{
    int i8, i4, k, b;
    int n;
    if (fy_part_pred(p->ctx.Type(), 0) == 5)
        p->ctx.Flags()->dc |= fy_residual(p, p->ctx.Res()->dc, 16, 0, 0, 0);
    n = 0;
    for (i8 = 0; i8 < 4; i8++) {
        if (!(p->ctx.T8()) || !p->ctx.Cabac()) {
            int bit = 1 << i8;
            for (i4 = 0; i4 < 4; i4++, n++) {
                if (p->ctx.Cbp() & bit) {
                    int r;
                    if (fy_part_pred(p->ctx.Type(), 0) != 5)
                        r = fy_residual(p, p->ctx.Res()->coef4[n], 16, 2, n, 0);
                    else
                        r = fy_residual(p, &p->ctx.Res()->coef4[n][1], 15, 1, n, 0);
                    int nz = r != 0;
                    p->ctx.Flags()->nz4 |= nz << n;
                    p->ctx.Flags()->nz8 |= nz << i8;
                    if (!p->ctx.Cabac() && (p->ctx.T8()))
                        for (k = 0; k < 16; k++)
                            p->ctx.Res()->coef8[i8][k * 4 + i4] = p->ctx.Res()->coef4[n][k];
                }
            }
        } else {
            int bit = 1 << i8;
            if (p->ctx.Cbp() & bit) {
                n = i8 * 4;
                int r = fy_residual(p, p->ctx.Res()->coef8[i8], 64, 5, i8, 0);
                p->ctx.Flags()->nz4 |= r << n;
                p->ctx.Flags()->nz8 |= r << i8;
            }
        }
        if (p->ctx.T8()) {
            int m;
            if (!p->ctx.Cabac()) {
                m = 0;
                for (k = 0; k < 4; k++)
                    m |= (1 << (i8 * 4 + k)) & p->ctx.Flags()->nz4;
            } else
                m = p->ctx.Flags()->nz4 & (1 << (i8 * 4));
            if (m)
                for (k = 0; k < 4; k++)
                    p->ctx.Flags()->nz4 |= 1 << (i8 * 4 + k);
        }
    }
    if (p->ctx.Chroma()) {
        if (p->ctx.CbpC() & 3)
            for (k = 0; k < 2; k++)
            {
                int t = p->ctx.Flags()->cdc[k];
                p->ctx.Flags()->cdc[k] = fy_residual(p, p->ctx.Res()->cdc[k], 4, 3, 0, k) ? t | 1 : t;
            }
        if (p->ctx.CbpC() & 2)
            for (k = 0; k < 2; k++)
                for (b = 0; b < 4; b++)
                    p->ctx.Flags()->cac[k] |= fy_residual(p, &p->ctx.Res()->cac[k][b][1], 15, 4, b, k) << b;
        p->ctx.Res()->cbp = p->ctx.CbpC();
    }
}
