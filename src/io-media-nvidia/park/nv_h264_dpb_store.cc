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
    char pad56[84 - 56];
    int x84;
};

struct gc_pic {
    int flags;
    int ref_t;
    int ref_b;
    char pad12[52 - 12];
    int poc;
};

struct gc_dpb {
    char pad0[0x43c];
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
    volatile int count;
    gc_fs fs[17];
    gc_pic *cur;
    int x162c;
    int out_idx;
};

int gc_dpb_full(gc_dpb *d) __asm__("FUN_081df9e0");
int gc_dpb_empty(gc_dpb *d) __asm__("FUN_081dfa20");
int gc_dpb_bump(gc_dpb *d) __asm__("FUN_081dfa60");
void gc_dpb_field_pair(gc_dpb *d) __asm__("FUN_081dec40");
int gc_dpb_output(gc_dpb *d, int idx, int flags, int poc) __asm__("FUN_081e0280");

int gc_dpb_store(gc_dpb *d) __asm__("FUN_081de5e0");

int gc_dpb_store(gc_dpb *d)
{
    int i;
    __asm__ volatile ("" : : "r" (i));

    if (__builtin_expect(d->field, 1))
        { gc_dpb_field_pair(d); }
    if (d->nal_type == 5 && d->no_output) {
        for (i = 0; i < d->count; i++)
            { d->fs[i].flags = 0; }
    }
    for (i = 0; i < d->count; i++) {
        if ((!(d->fs[i].flags & 1) || (!d->fs[i].ref_t && !d->fs[i].out_t)) && (!(d->fs[i].flags & 2) || (!d->fs[i].ref_b && !d->fs[i].out_b)))
            { d->fs[i].flags = 0; }
    }
    if ((d->nal_type == 5 && !d->no_output) || d->idr) {
        while (!gc_dpb_empty(d))
            { gc_dpb_bump(d); }
    }
    if (d->field) {
        if (!d->cur->flags) {
            while (gc_dpb_full(d))
                { gc_dpb_bump(d); }
        }
        if (!d->s4 || !d->s8) {
            d->cur->flags |= 1;
            { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
            { register int c__ __asm__("r2") = 1; d->cur->ref_t = c__; }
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
        __asm__ volatile ("" : : "r" (d));
        d->cur->ref_b = 1;
        return 0;
    }
    while (gc_dpb_full(d)) {
        for (i = 0; i < d->count; i++) {
            if ((d->fs[i].flags & 1) && d->fs[i].ref_t && d->fs[i].poc_t <= d->cur->poc)
                { break; }
            if ((d->fs[i].flags & 2) && d->fs[i].ref_b && d->fs[i].poc_b <= d->cur->poc)
                { break; }
        }
        if (i >= d->count) {
            { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
            int idx = d->out_idx;
            gc_dpb_output(d, idx, d->fs[idx].flags, d->fs[idx].poc);
            __asm__ volatile ("" : : "r" (d));
            return 0;
        }
        gc_dpb_bump(d);
    }
    if (!d->s4 || !d->s8) {
        { register int c__ __asm__("r14") = 1; d->cur->ref_t = c__; }
        d->cur->flags |= 1;
    }
    if (!d->s4 || d->s8) {
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        d->cur->flags |= 2;
        d->cur->ref_b = 1;
    }
    return 0;
}
