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
    char pad448[0xdb0 - 0x448];
    int no_output;
    char padb4[0x103c - 0xdb4];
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

int gc_dpb_full(gc_dpb *d) __asm__("FUN_081df9e0");
int gc_dpb_empty(gc_dpb *d) __asm__("FUN_081dfa20");
void gc_dpb_bump(gc_dpb *d) __asm__("FUN_081dfa60");
void gc_dpb_field_pair(gc_dpb *d) __asm__("FUN_081dec40");
void gc_dpb_output(gc_dpb *d, int idx, int structure, int poc) __asm__("FUN_081e0280");

int gc_dpb_store(gc_dpb *d) __asm__("FUN_081de5e0");

static inline void out_cur(gc_dpb *d) { gc_dpb_output(d, d->out_idx, d->fs[d->out_idx].flags, d->fs[d->out_idx].poc); }
static inline void out_idx(gc_dpb *d, int idx) { gc_dpb_output(d, idx, d->fs[idx].flags, d->fs[idx].poc); }

int gc_dpb_store(gc_dpb *d)
{
    int i;
    if (d->field)
        gc_dpb_field_pair(d);
    if (d->nal_type == 5 && d->no_output) {
        for (i = 0; i < d->count; i++)
            d->fs[i].flags = 0;
    }
    for (i = 0; i < d->count; i++) {
        if ((!(d->fs[i].flags & 1) || (!d->fs[i].ref_t && !d->fs[i].out_t)) && (!(d->fs[i].flags & 2) || (!d->fs[i].ref_b && !d->fs[i].out_b)))
            d->fs[i].flags = 0;
    }
    if ((d->nal_type == 5 && !d->no_output) || d->idr) {
        while (!gc_dpb_empty(d))
            gc_dpb_bump(d);
    }
    if (d->field) {
        if (!d->cur->flags) {
            while (gc_dpb_full(d))
                gc_dpb_bump(d);
        }
        if (!d->s4 || !d->s8) {
            d->cur->flags |= 1;
            d->cur->ref_t = 1;
        }
        if (!d->s4 || d->s8) {
            d->cur->flags |= 2;
            d->cur->ref_b = 1;
        }
        return 0;
    }
    if (d->cur->flags) {
        d->cur->flags = 3;
        d->cur->ref_t = 1;
        d->cur->ref_b = 1;
        return 0;
    }
    for (;;) {
        if (gc_dpb_full(d)) {
            for (i = 0; i < d->count; i++) {
                if ((d->fs[i].flags & 1) && d->fs[i].ref_t && d->fs[i].poc_t <= d->cur->poc)
                    break;
                if ((d->fs[i].flags & 2) && d->fs[i].ref_b && d->fs[i].poc_b <= d->cur->poc)
                    break;
            }
            if (i < d->count) {
                gc_dpb_bump(d);
            } else {
                gc_dpb_output(d, d->out_idx, d->fs[d->out_idx].flags, d->fs[d->out_idx].poc);
                return 0;
            }
        } else {
            if (!d->s4 || !d->s8) {
                d->cur->flags |= 1;
                d->cur->ref_t = 1;
            }
            if (!d->s4 || d->s8) {
                d->cur->flags |= 2;
                d->cur->ref_b = 1;
            }
            return 0;
        }
    }
}
