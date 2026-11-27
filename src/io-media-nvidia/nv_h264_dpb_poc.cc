/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivsi3_i4=0x0804548c */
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
    int frame_num;
    int lt_idx;
    int poc_t;
    int poc_b;
    int poc;
    int fn_wrap;
    int pn_t;
    int pn_b;
    int lpn_t;
    int lpn_b;
    char pad76[88 - 76];
};

struct gc_dpb {
    int x0;
    int x4;
    int log2_max_fn;
    int poc_type;
    int log2_max_lsb;
    int off_non_ref;
    int off_t2b;
    int n_cycle;
    int off_ref[(0x43c - 32) / 4];
    int frame_num;
    int field;
    int bottom;
    int x448;
    int lsb;
    int delta_bottom;
    int delta0;
    int delta1;
    char pad45c[0x103c - 0x45c];
    int mmco5;
    int ref_idc;
    int nal_type;
    int hc;
    int count;
    gc_fs fs[17];
    gc_fs *cur;
    int x162c;
    int out_idx;
    int x1634;
    int x1638;
    int x163c;
    int x1640;
    int x1644;
    int x1648;
    int prev_msb;
    int prev_lsb;
    int prev_fno;
    int prev_fn;
    int prev_fno2;
    int prev_fn2;
};

void gc_dpb_poc0(gc_dpb *d) __asm__("FUN_081dfdc0");
void gc_dpb_poc1(gc_dpb *d) __asm__("FUN_081dff20");
void gc_dpb_poc2(gc_dpb *d) __asm__("FUN_081e00a0");
void gc_dpb_picnum(gc_dpb *d) __asm__("FUN_081e01c0");

void gc_dpb_poc0(gc_dpb *d)
{
    int msb;

    if (d->nal_type == 5) {
        d->prev_msb = 0;
        d->prev_lsb = 0;
    }
    int max_lsb = 1 << (d->log2_max_lsb + 4);
    if (d->lsb < d->prev_lsb && d->prev_lsb - d->lsb >= max_lsb / 2)
        msb = d->prev_msb + max_lsb;
    else if (d->lsb > d->prev_lsb && d->lsb - d->prev_lsb > max_lsb / 2)
        msb = d->prev_msb - max_lsb;
    else
        msb = d->prev_msb;
    if (!d->field || !d->bottom)
        d->cur->poc_t = msb + d->lsb;
    if (!d->field)
        d->cur->poc_b = d->cur->poc_t + d->delta_bottom;
    else if (d->bottom)
        d->cur->poc_b = msb + d->lsb;
    if (d->mmco5) {
        d->prev_msb = 0;
        if (!d->field) {
            int t = d->cur->poc_t;
            int b = d->cur->poc_b;
            d->prev_lsb = t - (t > b ? b : t);
        } else {
            d->prev_lsb = 0;
        }
    } else if (d->ref_idc) {
        d->prev_msb = msb;
        d->prev_lsb = d->lsb;
    }
}

void gc_dpb_poc1(gc_dpb *d)
{
    int in_cycle = 0;
    int cycle = 0;
    int fno = 0;
    int max_fn = 1 << (d->log2_max_fn + 4);
    int i;

    if (d->nal_type != 5) {
        if (d->prev_fn > d->frame_num)
            fno = d->prev_fno + max_fn;
        else
            fno = d->prev_fno;
    }
    int n = d->n_cycle;
    int abs_fn = 0;
    if (n)
        abs_fn = fno + d->frame_num;
    if (d->ref_idc == 0 && abs_fn > 0)
        abs_fn--;
    if (abs_fn > 0) {
        int t = abs_fn - 1;
        cycle = (unsigned int)t / (unsigned int)n;
        in_cycle = t - cycle * n;
    }
    int expected_delta = 0;
    for (i = 0; i < n; i++)
        expected_delta += d->off_ref[i];
    int expected = 0;
    if (abs_fn > 0) {
        expected = cycle * expected_delta;
        for (i = 0; i <= in_cycle; i++)
            expected += d->off_ref[i];
    }
    if (d->ref_idc == 0)
        expected += d->off_non_ref;
    if (!d->field) {
        d->cur->poc_t = expected + d->delta0;
        d->cur->poc_b = d->cur->poc_t + d->off_t2b + d->delta1;
    } else if (!d->bottom) {
        d->cur->poc_t = expected + d->delta0;
    } else {
        d->cur->poc_b = expected + d->off_t2b + d->delta0;
    }
    if (d->mmco5) {
        d->prev_fno = 0;
        d->prev_fn = 0;
    } else {
        d->prev_fno = fno;
        d->prev_fn = d->frame_num;
    }
}

void gc_dpb_poc2(gc_dpb *d)
{
    int max_fn = 1 << (d->log2_max_fn + 4);
    int fno = 0;
    int poc;

    if (d->nal_type != 5) {
        if (d->prev_fn2 > d->frame_num)
            fno = d->prev_fno2 + max_fn;
        else
            fno = d->prev_fno2;
    }
    poc = 0;
    if (d->nal_type != 5) {
        if (d->ref_idc == 0)
            poc = 2 * (fno + d->frame_num) - 1;
        else
            poc = 2 * (fno + d->frame_num);
    }
    if (!d->field) {
        d->cur->poc_t = poc;
        d->cur->poc_b = poc;
    } else if (d->bottom) {
        d->cur->poc_b = poc;
    } else {
        d->cur->poc_t = poc;
    }
    if (d->mmco5) {
        d->prev_fno2 = 0;
        d->prev_fn2 = 0;
    } else {
        d->prev_fno2 = fno;
        d->prev_fn2 = d->frame_num;
    }
}

void gc_dpb_picnum(gc_dpb *d)
{
    int max_fn = 1 << (d->log2_max_fn + 4);

    for (int i = 0; i < d->count; i++) {
        if (d->fs[i].frame_num > d->frame_num)
            d->fs[i].fn_wrap = d->fs[i].frame_num - max_fn;
        else
            d->fs[i].fn_wrap = d->fs[i].frame_num;
        if (!d->field) {
            d->fs[i].pn_t = d->fs[i].pn_b = d->fs[i].fn_wrap;
            d->fs[i].lpn_t = d->fs[i].lpn_b = d->fs[i].lt_idx;
        } else if (!d->bottom) {
            d->fs[i].pn_t = 2 * d->fs[i].fn_wrap + 1;
            d->fs[i].pn_b = 2 * d->fs[i].fn_wrap;
            d->fs[i].lpn_t = 2 * d->fs[i].lt_idx + 1;
            d->fs[i].lpn_b = 2 * d->fs[i].lt_idx;
        } else {
            d->fs[i].pn_t = 2 * d->fs[i].fn_wrap;
            d->fs[i].pn_b = 2 * d->fs[i].fn_wrap + 1;
            d->fs[i].lpn_t = 2 * d->fs[i].lt_idx;
            d->fs[i].lpn_b = 2 * d->fs[i].lt_idx + 1;
        }
    }
}
