/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gc_fs {
    int flags;
    int ref_t;
    int ref_b;
    int x12;
    int x16;
    int x20;
    int out_t;
    int out_b;
    int x32;
    int x36;
    int x40;
    int poc_t;
    int poc_b;
    int poc;
    int x56;
    char pad60[88 - 60];
};

struct gc_dpb {
    char pad0[0x41c];
    int max_ref;
    char pad420[0x43c - 0x420];
    int s0;
    int s4;
    int s8;
    char pad448[0x103c - 0x448];
    int idr;
    int field;
    int nal_type;
    int hc;
    int count;
    gc_fs fs[17];
    gc_fs *cur;
    int x162c;
    int out_idx;
};

void gc_dpb_sliding(gc_dpb *d) __asm__("FUN_081df360");

void gc_dpb_sliding(gc_dpb *d)
{
    int i;

    if (d->s4 && (!d->s8 ? d->cur->out_b : d->cur->out_t) == 1) {
        if (!d->s8)
            d->cur->out_t = 1;
        else
            d->cur->out_b = 1;
        return;
    }
    int n_short = 0;
    int n_long = 0;
    for (i = 0; i < d->count; i++) {
        if (d->fs[i].flags) {
            if (d->fs[i].out_t == 1 || d->fs[i].out_b == 1)
                n_short++;
            if (d->fs[i].out_t == 2 || d->fs[i].out_b == 2)
                n_long++;
        }
    }
    if (n_short + n_long >= d->max_ref) {
        int min_i = 0;
        int min = 0x10000;
        for (i = 0; i < d->count; i++) {
            if (d->fs[i].flags && (d->fs[i].out_t == 1 || d->fs[i].out_b == 1)) {
                if (d->fs[i].x56 < min) {
                    min_i = i;
                    min = d->fs[i].x56;
                }
            }
        }
        d->fs[min_i].out_t = 0;
        d->fs[min_i].out_b = 0;
    }
}
