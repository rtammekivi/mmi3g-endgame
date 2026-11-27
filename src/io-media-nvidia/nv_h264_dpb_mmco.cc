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
    int lt_idx;
    int poc_t;
    int poc_b;
    int poc;
    int x56;
    int pn_t;
    int pn_b;
    int lpn_t;
    int lpn_b;
    char pad76[88 - 76];
};

struct gc_mmco {
    int op;
    int diff;
    int lpn;
    int lt_idx;
    int max_lt;
};

struct gc_dpb {
    char pad0[0x43c];
    int frame_num;
    int s4;
    int s8;
    char pad448[0xdbc - 0x448];
    gc_mmco mmco[(0x103c - 0xdbc) / 20];
    int idr;
    int field;
    int nal_type;
    int hc;
    int count;
    gc_fs fs[17];
    gc_fs *cur;
    int max_lt;
    int out_idx;
};

void gc_dpb_mmco(gc_dpb *d) __asm__("FUN_081df4e0");

void gc_dpb_mmco(gc_dpb *d)
{
    int cur_pn;
    int k;
    int i;
    int pn;

    if (!d->s4)
        cur_pn = d->frame_num;
    else
        cur_pn = 2 * d->frame_num + 1;
    k = 0;
    do {
        switch (d->mmco[k].op) {
        case 1: {
            pn = cur_pn - d->mmco[k].diff - 1;
            for (i = 0; i < d->count; i++) {
                if (d->fs[i].flags) {
                    if (d->fs[i].out_t == 1 && d->fs[i].pn_t == pn)
                        d->fs[i].out_t = 0;
                    if (d->fs[i].out_b == 1 && d->fs[i].pn_b == pn)
                        d->fs[i].out_b = 0;
                }
            }
            break;
        }
        case 2:
            for (i = 0; i < d->count; i++) {
                if (d->fs[i].flags) {
                    if (d->fs[i].out_t == 2 && d->fs[i].lpn_t == d->mmco[k].lpn)
                        d->fs[i].out_t = 0;
                    if (d->fs[i].out_b == 2 && d->fs[i].lpn_b == d->mmco[k].lpn)
                        d->fs[i].out_b = 0;
                }
            }
            break;
        case 3: {
            pn = cur_pn - d->mmco[k].diff - 1;
            for (i = 0; i < d->count; i++) {
                if (d->fs[i].flags) {
                    if (d->fs[i].out_t == 2 && d->fs[i].lt_idx == d->mmco[k].lt_idx) {
                        if (d->fs[i].out_b != 1 || d->fs[i].pn_b != pn)
                            d->fs[i].out_t = 0;
                    }
                    if (d->fs[i].out_b == 2 && d->fs[i].lt_idx == d->mmco[k].lt_idx) {
                        if (d->fs[i].out_t != 1 || d->fs[i].pn_t != pn)
                            d->fs[i].out_b = 0;
                    }
                    if (d->fs[i].out_t == 1 && d->fs[i].pn_t == pn) {
                        d->fs[i].out_t = 2;
                        d->fs[i].lt_idx = d->mmco[k].lt_idx;
                    }
                    if (d->fs[i].out_b == 1 && d->fs[i].pn_b == pn) {
                        d->fs[i].out_b = 2;
                        d->fs[i].lt_idx = d->mmco[k].lt_idx;
                    }
                }
            }
            break;
        }
        case 4:
            d->max_lt = d->mmco[k].max_lt - 1;
            for (i = 0; i < d->count; i++) {
                if (d->fs[i].flags) {
                    if (d->fs[i].out_t == 2 && d->fs[i].lt_idx > d->max_lt)
                        d->fs[i].out_t = 0;
                    if (d->fs[i].out_b == 2 && d->fs[i].lt_idx > d->max_lt)
                        d->fs[i].out_b = 0;
                }
            }
            break;
        case 5: {
            for (i = 0; i < d->count; i++) {
                d->fs[i].out_t = 0;
                d->fs[i].out_b = 0;
            }
            d->max_lt = -1;
            gc_fs *p = d->cur;
            p->x36 = 0;
            p->poc_t -= p->poc;
            p->poc_b -= p->poc;
            p->poc = 0;
            break;
        }
        case 6:
            for (i = 0; i < d->count; i++) {
                if (d->fs[i].flags && i != d->out_idx) {
                    if (d->fs[i].out_t == 2 && d->fs[i].lt_idx == d->mmco[k].lt_idx)
                        d->fs[i].out_t = 0;
                    if (d->fs[i].out_b == 2 && d->fs[i].lt_idx == d->mmco[k].lt_idx)
                        d->fs[i].out_b = 0;
                }
            }
            if (!d->s4 || !d->s8)
                d->cur->out_t = 2;
            if (!d->s4 || d->s8)
                d->cur->out_b = 2;
            d->cur->lt_idx = d->mmco[k].lt_idx;
            break;
        }
    } while (d->mmco[k++].op);
}
