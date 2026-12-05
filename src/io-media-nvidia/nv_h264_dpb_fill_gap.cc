/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 __movstr_i4_odd=0x0804527c __sdivsi3_i4=0x08045000 */
#include <vector>

extern "C" void FUN_0824ba40(int n) __asm__("FUN_0824ba40");

struct gc_hdr {
    char pad0[16];
    int s0;
    int s4;
    int s8;
    char pad28[40 - 28];
    int x40;
    int x44;
    char pad48[0x98c - 48];
    int x98c;
    char pad990[0xc10 - 0x990];
    int idr;
    int field;
    int nal_type;
};

struct gc_fs {
    int flags;
    long ref_t;
    long ref_b;
    long x12;
    long x16;
    long x20;
    int x24;
    int x28;
    long x32;
    int x36;
    char pad40[76 - 40];
    int x76;
    int x80;
    int x84;
};

struct gc_dpb {
    char pad0[8];
    int log2_fn;
    int poc_type;
    char pad16[0x42c - 16];
    gc_hdr hdr;
    int hold;
    int count;
    gc_fs fs[17];
    gc_fs *cur;
    int x162c;
    int out_idx;
    int a;
    int b;
    int x163c;
    int x1640;
    int x1644;
    int prev_fn;
};

int gc_dpb_full(gc_dpb *d) throw() __asm__("FUN_081df9e0");
void gc_dpb_bump(gc_dpb *d) __asm__("FUN_081dfa60");
void gc_dpb_decode_poc(gc_dpb *d) __asm__("FUN_081dfcc0");
void gc_dpb_picnum(gc_dpb *d) throw() __asm__("FUN_081e01c0");
void gc_dpb_sliding(gc_dpb *d) throw() __asm__("FUN_081df360");

void gc_dpb_fill_gap(gc_dpb *d) __asm__("FUN_081ded80");

void gc_dpb_fill_gap(gc_dpb *d)
{
    int max = 1 << (d->log2_fn + 4);
    if (d->hdr.nal_type == 5)
        d->prev_fn = 0;
    if (d->hdr.s0 != d->prev_fn) {
        gc_hdr saved = d->hdr;
        int unused = (d->prev_fn + 1) % max;
        while (unused != saved.s0) {
            d->hdr.s0 = unused;
            d->hdr.s4 = 0;
            d->hdr.s8 = 0;
            d->hdr.field = 1;
            d->hdr.nal_type = 1;
            d->hdr.x44 = 0;
            d->hdr.x98c = 0;
            d->hdr.x40 = 0;
            while (gc_dpb_full(d))
                gc_dpb_bump(d);
            std::vector<int> v;
            for (d->out_idx = 0; d->out_idx < d->count; d->out_idx++) {
                if (!d->fs[d->out_idx].flags) {
                    if (!d->fs[d->out_idx].x84)
                        break;
                    v.push_back(d->out_idx);
                }
            }
            if (d->out_idx >= d->count) {
                if (v.size() != 0) {
                    int found = 0;
                    while (!d->hold) {
                        for (int i = 0; i < (int)v.size(); i++) {
                            if (!d->fs[v[i]].x84) {
                                d->out_idx = v[i];
                                found = 1;
                                break;
                            }
                        }
                        if (found)
                            break;
                        FUN_0824ba40(10);
                    }
                    if (d->hold)
                        d->out_idx = 0;
                } else
                    d->out_idx = 0;
            }
            gc_fs *f = &d->fs[d->out_idx];
            d->cur = f;
            f->x36 = d->hdr.s0;
            f->x20 = 0;
            if (d->poc_type)
                gc_dpb_decode_poc(d);
            gc_dpb_picnum(d);
            gc_dpb_sliding(d);
            d->cur->x16 = 1;
            d->cur->x12 = 0;
            d->cur->x32 = 1;
            d->cur->x28 = 1;
            d->cur->ref_b = 0;
            d->cur->x24 = 1;
            d->cur->ref_t = 0;
            d->cur->flags = 3;
            for (int i = 0; i < d->count; i++) {
                if ((!(d->fs[i].flags & 1) || (!d->fs[i].ref_t && !d->fs[i].x24))
                    && (!(d->fs[i].flags & 2) || (!d->fs[i].ref_b && !d->fs[i].x28)))
                    d->fs[i].flags = 0;
            }
            d->prev_fn = d->hdr.s0;
            unused = (unused + 1) % max;
        }
        d->hdr = saved;
    }
    if (d->hdr.idr)
        d->prev_fn = 0;
    else if (d->hdr.field)
        d->prev_fn = d->hdr.s0;
}
