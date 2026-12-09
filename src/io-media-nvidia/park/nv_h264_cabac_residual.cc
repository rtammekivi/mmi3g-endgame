/* asmtree-cflags: -gcc=q3.3 -O2 -frename-registers -fno-gcse -fomit-frame-pointer -fno-strict-aliasing */
struct fz_ycoef {
    short blk[16][16];
    short dc[16];
    short cac[8][16];
    short cdc[2][4];
    short blk8[4][64];
};

struct fz_yflags {
    unsigned short flags;
    unsigned short cbf;
    unsigned char cbf8;
    unsigned char dc;
    unsigned char cac[2];
    unsigned char cdc[2];
};

struct fz_ymb {
    int x0;
    short type;
};

struct fz_ysub {
    int x0;
    fz_yflags *flags;
    fz_yflags *cur_flags;
    fz_ymb *mbs;
    fz_ymb *cur;
    fz_ycoef *res;
    fz_ycoef *cur_res;
};

struct fz_ysh {
    int field;
};

struct fz_ysps {
    char pad0[32];
    int chroma;
    char pad24[0x580 - 36];
    int frame_mbs_only;
    int mbaff;
};

struct fz_yslice {
    char pad0[20];
    int field_pic;
};

struct fz_yctx {
    char pad0[64];
    fz_ysub sub;
    char pad5c[0x4ef0 - 0x5c];
    int cbp;
    int cbp_c;
    char pad4ef8[0x6c7c - 0x4ef8];
    fz_ysh sh;
    char pad6c80[0x7114 - 0x6c80];
    fz_ysps *sps;
    char pad7118[0x7d38 - 0x7118];
    fz_yslice *slice;
};

struct fz_xparser {
    char pad0[68];
    fz_yctx ctx;

    int fz_resid_luma_dc(short *c, int intra) __asm__("FUN_081d6b00");
    int fz_resid_luma_ac(short *c, int blk, int field) __asm__("FUN_081d6b80");
    int fz_resid_luma_4x4(short *c, int blk, int field) __asm__("FUN_081d6c00");
    int fz_resid_chroma_dc(short *c, int comp, int field) __asm__("FUN_081d6ca0");
    int fz_resid_chroma_ac(short *c, int blk, int comp, int field) __asm__("FUN_081d6d20");
    int fz_resid_luma_8x8(short *c, int blk, int frame) __asm__("FUN_081d6dc0");
    void fz_residual() __asm__("FUN_081d6740");
};

int fz_part_pred(unsigned int t, int i) __asm__("FUN_0824d940");

void fz_xparser::fz_residual()
{
    int frame = 0;
    fz_yctx *c = &ctx;
    if (c->sps->frame_mbs_only
        || (c->slice->field_pic == 0 && (c->sps->mbaff == 0 || c->sh.field == 0)))
        frame = 1;

    if (fz_part_pred(c->sub.cur->type, 0) == 5) {
        c->sub.cur_flags->dc |= fz_resid_luma_dc(c->sub.cur_res->dc, frame);
        if (c->cbp) {
            for (int b8 = 0; b8 < 4; b8++)
                for (int k = 0; k < 4; k++) {
                    int r = fz_resid_luma_ac(&c->sub.cur_res->blk[b8 * 4 + k][1], b8 * 4 + k, frame);
                    c->sub.cur_flags->cbf |= r << (b8 * 4 + k);
                }
        }
    } else if (!(c->sub.cur_flags->flags & 16)) {
        for (int b8 = 0; b8 < 4; b8++) {
            int m = 1 << b8;
            if (c->cbp & m) {
                int n = b8 * 4;
                for (int k = 0; k < 4; k++) {
                    int r = fz_resid_luma_4x4(c->sub.cur_res->blk[n + k], n + k, frame);
                    c->sub.cur_flags->cbf |= r << (n + k);
                }
            }
        }
    } else {
        for (int b8 = 0; b8 < 4; b8++) {
            int m = 1 << b8;
            if (c->cbp & m)
                if (__builtin_expect(fz_resid_luma_8x8(c->sub.cur_res->blk8[b8], b8, frame), 1)) {
                    c->sub.cur_flags->cbf8 |= m;
                    for (int k = 0; k < 4; k++)
                        c->sub.cur_flags->cbf |= 1 << (b8 * 4 + k);
                }
        }
    }
    if (c->sps->chroma && c->cbp_c) {
        c->sub.cur_flags->cdc[0] = fz_resid_chroma_dc(c->sub.cur_res->cdc[0], 0, frame);
        c->sub.cur_flags->cdc[1] = fz_resid_chroma_dc(c->sub.cur_res->cdc[1], 1, frame);
        if (c->cbp_c == 2) {
            c->sub.cur_flags->cac[0] |= fz_resid_chroma_ac(&c->sub.cur_res->cac[0][1], 0, 0, frame);
            c->sub.cur_flags->cac[0] |= fz_resid_chroma_ac(&c->sub.cur_res->cac[1][1], 1, 0, frame) << 1;
            c->sub.cur_flags->cac[0] |= fz_resid_chroma_ac(&c->sub.cur_res->cac[2][1], 2, 0, frame) << 2;
            c->sub.cur_flags->cac[0] |= fz_resid_chroma_ac(&c->sub.cur_res->cac[3][1], 3, 0, frame) << 3;
            c->sub.cur_flags->cac[1] |= fz_resid_chroma_ac(&c->sub.cur_res->cac[4][1], 0, 1, frame);
            c->sub.cur_flags->cac[1] |= fz_resid_chroma_ac(&c->sub.cur_res->cac[5][1], 1, 1, frame) << 1;
            c->sub.cur_flags->cac[1] |= fz_resid_chroma_ac(&c->sub.cur_res->cac[6][1], 2, 1, frame) << 2;
            c->sub.cur_flags->cac[1] |= fz_resid_chroma_ac(&c->sub.cur_res->cac[7][1], 3, 1, frame) << 3;
        }
    }
}
