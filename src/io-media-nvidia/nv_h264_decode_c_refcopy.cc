/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gr_slice {
    char pad[6];
    unsigned char field;
};

struct gr_pic {
    char pad[0x36c];
    int a;
    int b;
    char pad374[0x37c - 0x374];
    int poc0[2][32];
    int poc1[2][32];
    char pad57c[0x584 - 0x57c];
    int mv0[2][32][2];
    int mv1[2][32][2];
};

struct gr_mb {
    char pad[0x20];
    int poc0[2];
    int poc1[2];
    int mv0[2][2];
    int mv1[2][2];
    int ref[2];
    int a;
    int b;
};

struct gr_ctx {
    char pad[0x18f0];
    gr_pic *pic;
    char pad18f4[0x190c - 0x18f4];
    int mbaff;
    char pad1910[0x1c64 - 0x1910];
    gr_slice *slice;

    void CopyRef(gr_mb *mb, int list) __asm__("FUN_081e7ea0");
};

void gr_ctx::CopyRef(gr_mb *mb, int list)
{
    int r;
    if (mbaff == 1 && slice->field)
        r = mb->ref[list] >> 1;
    else
        r = mb->ref[list];
    mb->a = pic->a;
    mb->poc0[list] = pic->poc0[list][r];
    mb->poc1[list] = pic->poc1[list][r];
    mb->b = pic->b;
    for (int i = 0; i < 2; i++) {
        mb->mv0[i][list] = pic->mv0[list][r][i];
        mb->mv1[i][list] = pic->mv1[list][r][i];
    }
}
