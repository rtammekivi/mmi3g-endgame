/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 __movstr_i4_odd=0x0804527c */
#include <vector>

extern "C" void FUN_0824ba40(int n) __asm__("FUN_0824ba40");

struct gc_hdr {
    char pad0[16];
    int s0;
    int s4;
    int s8;
    char pad28[0xc10 - 28];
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
    char pad0[0x42c];
    gc_hdr hdr;
    int hold;
    int count;
    gc_fs fs[17];
    gc_fs *cur;
    int x162c;
    int out_idx;
    int a;
    int b;
};

void gc_dpb_prep(gc_dpb *d) __asm__("FUN_081ded80");
void gc_dpb_decode_poc(gc_dpb *d) __asm__("FUN_081dfcc0");
void gc_dpb_picnum(gc_dpb *d) __asm__("FUN_081e01c0");

int gc_dpb_new_pic(gc_dpb *d, const gc_hdr *h, int a, int b) __asm__("FUN_081de180");

int gc_dpb_new_pic(gc_dpb *d, const gc_hdr *h, int a, int b)
{
    d->hdr = *h;
    d->a = a;
    d->b = b;
    gc_dpb_prep(d);
    if (((d->fs[d->out_idx].flags == 1 || d->fs[d->out_idx].flags == 2) && d->hdr.s4
         && ((d->fs[d->out_idx].flags == 1 && d->hdr.s8) || (d->fs[d->out_idx].flags == 2 && !d->hdr.s8))
         && !d->fs[d->out_idx].x16 && !d->hdr.field)
        || (d->fs[d->out_idx].x16 && d->hdr.field && d->fs[d->out_idx].x36 == d->hdr.s0 && d->hdr.nal_type != 5
            && !d->hdr.idr)) {
        d->cur->x20 = 1;
    } else {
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
        f->x28 = 0;
        d->cur = f;
        f->ref_b = 0;
        f->x24 = 0;
        f->ref_t = 0;
        f->x16 = d->hdr.field != 0;
        f->x12 = d->hdr.s8 == 0;
        f->x20 = 0;
        f->x32 = 0;
        f->x36 = d->hdr.s0;
        f->x76 = d->a;
        f->x80 = d->b;
        if (d->hdr.s4)
            f->x80 *= 2;
    }
    gc_dpb_decode_poc(d);
    gc_dpb_picnum(d);
    return 0;
}
