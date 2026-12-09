/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse -fno-rerun-cse-after-loop */
struct gr_slice {
    char pad[6];
    unsigned char field;
};

struct gr_pic {
    char pad[0x36c];
    int a;
    int b;
    char pad374[0x37c - 0x374];
    int poc0[64];
    int poc1[64];
    char pad57c[0x584 - 0x57c];
    int mv0[64][2];
    int mv1[64][2];
};

struct gr_ctx {
    char pad[0x18f0];
    gr_pic *pic;
    char pad18f4[0x190c - 0x18f4];
    int mbaff;
    char pad1910[0x1c64 - 0x1910];
    gr_slice *slice;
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

void gr_copy_ref(gr_ctx *d, gr_mb *mb, int list) __asm__("FUN_081e7ea0");

void gr_copy_ref(gr_ctx *d, gr_mb *const mb, const int list)
{
    int *rp = &mb->ref[list];
    int r;
    if (d->mbaff == 1 && d->slice->field)
        r = *rp >> 1;
    else
        r = *rp;
    int k = list * 32 + r;
    __asm__ volatile ("" : : "r" (list));
    gr_pic *p = d->pic;
    mb->a = p->a;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    mb->poc0[list] = p->poc0[k];
    mb->poc1[list] = p->poc1[k];
    mb->b = p->b;
    for (int i = 0; i < 2; i++) {
        mb->mv0[i][list] = p->mv0[k][i];
        mb->mv1[i][list] = p->mv1[k][i];
    }
}
