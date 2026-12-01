/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gr_pic {
    char pad[8];
    int bframe;
};

struct gr_slice_hdr {
    char pad[0x90];
    int direct_temporal;
    int direct_mode;
};

struct gr_ctx {
    char pad[0xc];
    int x0c;
    char pad10[0x18ec - 0x10];
    gr_slice_hdr *sh;
    gr_pic *pic;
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
    int pred;
};

void gr_copy_ref(gr_ctx *d, gr_mb *mb, int list) __asm__("FUN_081e7ea0");
void gr_direct(int *c, int *ref, int *a, int *poc0, int *poc1) __asm__("FUN_081e5800");

void gr_sel_ref(gr_ctx *d, gr_mb *mb) __asm__("FUN_081e7d60");
void gr_sel_ref(gr_ctx *d, gr_mb *mb)
{
    if (!d->pic->bframe) {
        if (!d->sh->direct_temporal) {
            mb->b = -1;
            mb->a = -1;
            return;
        }
        gr_copy_ref(d, mb, 0);
        return;
    }
    int m = d->sh->direct_mode;
    if (!m) {
        mb->b = -1;
        mb->a = -1;
        return;
    }
    if (m == 1) {
        if (mb->pred & 1)
            gr_copy_ref(d, mb, 0);
        if (mb->pred & 2)
            gr_copy_ref(d, mb, 1);
        return;
    }
    if (mb->pred == 3) {
        gr_direct(&d->x0c, mb->ref, &mb->a, mb->poc0, mb->poc1);
        mb->b = mb->a;
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++) {
                mb->mv0[i][j] = mb->poc0[j];
                mb->mv1[i][j] = mb->poc1[j];
            }
    } else {
        mb->b = -1;
        mb->a = -1;
    }
}
