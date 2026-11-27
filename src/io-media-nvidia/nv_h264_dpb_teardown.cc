/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 memmove=0x080450d8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

extern "C" void _ZdlPv(void *p);

extern char gc_dpb_base_vt[] __asm__("d_082bb0f4");

struct gc_fs {
    int flags;
    int ref_t;
    int ref_b;
    int x12;
    int x16;
    int x20;
    int out_t;
    int out_b;
    char pad32[88 - 32];
};

struct gc_dpb {
    void *vt;
    char pad4[0x103c - 4];
    int idr;
    int ref_idc;
    int nal_type;
    int hold;
    int count;
    gc_fs fs[17];
};

int gc_dpb_empty(gc_dpb *d) __asm__("FUN_081dfa20");
void gc_dpb_bump(gc_dpb *d) __asm__("FUN_081dfa60");

void gc_dpb_flush(gc_dpb *d) __asm__("FUN_081e0340");
void gc_dpb_dtor(gc_dpb *d) __asm__("FUN_081e0400");
void gc_dpb_dtor0(gc_dpb *d) __asm__("FUN_081e0420");

void gc_dpb_flush(gc_dpb *d)
{
    int i;

    for (i = 0; i < d->count; i++) {
        d->fs[i].out_t = 0;
        d->fs[i].out_b = 0;
    }
    for (i = 0; i < d->count; i++) {
        if ((!(d->fs[i].flags & 1) || (!d->fs[i].ref_t && !d->fs[i].out_t)) && (!(d->fs[i].flags & 2) || (!d->fs[i].ref_b && !d->fs[i].out_b)))
            d->fs[i].flags = 0;
    }
    while (!gc_dpb_empty(d))
        gc_dpb_bump(d);
}

void gc_dpb_dtor(gc_dpb *d)
{
    d->vt = gc_dpb_base_vt + 8;
}

void gc_dpb_dtor0(gc_dpb *d)
{
    d->vt = gc_dpb_base_vt + 8;
    _ZdlPv(d);
}

template void std::vector<int>::_M_insert_aux(std::vector<int>::iterator pos, const int &x);

__asm__(".global FUN_081e0440\n.set FUN_081e0440, _ZNSt6vectorIiSaIiEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPiS1_EERKi");
