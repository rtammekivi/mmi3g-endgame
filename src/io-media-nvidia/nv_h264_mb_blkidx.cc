/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fz_bmb {
    int x0;
    int part;
    char pad[112 - 8];
};

struct fz_bctx {
    char pad0[0x4f54];
    fz_bmb *mbs;
};

extern const int fz_blk_tbl[] __asm__("d_082baf6c");

int fz_blk_index(fz_bctx *p, int mb, int x, int y) __asm__("FUN_081d7140");

int fz_blk_index(fz_bctx *p, int mb, int x, int y)
{
    int r = -1;
    if (mb >= 0) {
        int part = p->mbs[mb].part;
        int b8 = (y & 2) | (x >> 1);
        r = (mb << 4) | (fz_blk_tbl[(part & 3) * 4 + b8] << 2);
        int sub = (part >> (b8 * 2 + 2)) & 3;
        r |= fz_blk_tbl[(sub * 2 + (y & 1)) * 2 + (x & 1)];
    }
    return r;
}
