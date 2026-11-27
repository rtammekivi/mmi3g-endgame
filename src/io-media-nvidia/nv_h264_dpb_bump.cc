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
    char pad56[88 - 56];
};

struct gc_dpb {
    int x0;
    int x4;
    int x8;
    int poc_type;
    char pad16[0x43c - 16];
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

void gc_dpb_output(gc_dpb *d, int idx, int structure, int poc) __asm__("FUN_081e0280");
void gc_dpb_poc0(gc_dpb *d) __asm__("FUN_081dfdc0");
void gc_dpb_poc1(gc_dpb *d) __asm__("FUN_081dff20");
void gc_dpb_poc2(gc_dpb *d) __asm__("FUN_081e00a0");

int gc_dpb_full(gc_dpb *d) __asm__("FUN_081df9e0");
int gc_dpb_empty(gc_dpb *d) __asm__("FUN_081dfa20");
void gc_dpb_bump(gc_dpb *d) __asm__("FUN_081dfa60");
void gc_dpb_decode_poc(gc_dpb *d) __asm__("FUN_081dfcc0");

int gc_dpb_full(gc_dpb *d)
{
    int n = 0;
    for (int i = 0; i < d->count; i++)
        if (d->fs[i].flags)
            n++;
    return n >= d->count - 3;
}

int gc_dpb_empty(gc_dpb *d)
{
    int n = 0;
    for (int i = 0; i < d->count; i++)
        if (d->fs[i].flags)
            n++;
    return n == 0;
}

void gc_dpb_bump(gc_dpb *d)
{
    int min = 0x7fffffff;
    int idx = -1;

    for (int i = 0; i < d->count; i++) {
        if (d->fs[i].flags) {
            if ((d->fs[i].flags & 1) && d->fs[i].ref_t && d->fs[i].poc_t < min) {
                min = d->fs[i].poc_t;
                idx = i;
            }
            if ((d->fs[i].flags & 2) && d->fs[i].ref_b && d->fs[i].poc_b < min) {
                min = d->fs[i].poc_b;
                idx = i;
            }
        }
    }
    if (idx < 0)
        return;
    if (!d->fs[idx].x16 && d->fs[idx].x20 && d->fs[idx].flags == 3 && d->fs[idx].ref_t && d->fs[idx].ref_b
        && d->fs[idx].poc_t == d->fs[idx].poc_b) {
        gc_dpb_output(d, idx, 3, d->fs[idx].poc);
        d->fs[idx].ref_t = 0;
        d->fs[idx].ref_b = 0;
    } else if (d->fs[idx].x16 && d->fs[idx].x20 && d->fs[idx].flags == 3 && d->fs[idx].ref_t && d->fs[idx].ref_b
               && d->fs[idx].poc_t == d->fs[idx].poc_b) {
        gc_dpb_output(d, idx, 3, d->fs[idx].poc);
        d->fs[idx].ref_t = 0;
        d->fs[idx].ref_b = 0;
    } else if (d->fs[idx].flags == 3 && d->fs[idx].ref_t && d->fs[idx].ref_b) {
        gc_dpb_output(d, idx, 3, d->fs[idx].poc);
        d->fs[idx].ref_t = 0;
        d->fs[idx].ref_b = 0;
    } else if (d->fs[idx].flags == 1) {
        gc_dpb_output(d, idx, 1, d->fs[idx].poc_t);
        d->fs[idx].ref_t = 0;
    } else {
        gc_dpb_output(d, idx, 2, d->fs[idx].poc_b);
        d->fs[idx].ref_b = 0;
    }
    int f = d->fs[idx].flags;
    if ((!(f & 1) || (!d->fs[idx].ref_t && !d->fs[idx].out_t)) && (!(f & 2) || (!d->fs[idx].ref_b && !d->fs[idx].out_b)))
        d->fs[idx].flags = 0;
}

void gc_dpb_decode_poc(gc_dpb *d)
{
    switch ((unsigned int)d->poc_type) {
    case 0:
        gc_dpb_poc0(d);
        break;
    case 1:
        gc_dpb_poc1(d);
        break;
    case 2:
        gc_dpb_poc2(d);
        break;
    }
    if (!d->s4 || d->cur->x20) {
        gc_fs *p = d->cur;
        int b = p->poc_b;
        int t = p->poc_t;
        p->poc = t > b ? b : t;
    } else {
        d->cur->poc = !d->s8 ? d->cur->poc_t : d->cur->poc_b;
    }
}
