/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> gx_ustr;
template<> void gx_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gx_ustr::size_type gx_ustr::_S_empty_rep_storage[4];

struct gx_elem {
    int a;
    int b;
};

struct gx_vec {
    gx_elem *first;
    gx_elem *last;
    unsigned size() const { return last - first; }
    gx_elem &operator[](unsigned i) { return first[i]; }
};

struct gx_opts {
    int pad[4];
    int fixup;
    int sort;
};

struct gx_src;
struct gx_obj {
    int lookup(gx_src *b, gx_opts *c, gx_vec *d) __asm__("FUN_08238aa0");
};

int gx_resolve(gx_src *b, gx_ustr *s, int *found) __asm__("FUN_08270ec0");
int gx_fallback(gx_src *b, gx_opts *c, gx_vec *d) __asm__("FUN_08229360");
int gx_prepare(gx_obj *a) __asm__("FUN_08232fa0");
int gx_collect(gx_obj *a, gx_ustr *s, gx_opts *c, gx_vec *d) __asm__("FUN_08238200");
void gx_sort(gx_vec *d) __asm__("FUN_08173f00");
void gx_elem_fix(gx_elem *e, int *found) __asm__("FUN_08271740");

int gx_obj::lookup(gx_src *const b, gx_opts *const c, gx_vec *const d)
{
    gx_ustr s;
    int found = 0;
    gx_resolve(b, &s, &found);
    if (!found)
        return gx_fallback(b, c, d);
    int r = gx_prepare(this);
    if (__builtin_expect(r < 0, 1))
        return r;
    unsigned n = d->size();
    int r2 = gx_collect(this, &s, c, d);
    if (c->sort)
        gx_sort(d);
    if (c->fixup)
        for (unsigned i = 0;; i++) {
            if (i >= d->size())
                break;
            if (i >= n)
                gx_elem_fix(&(*d)[i], &found);
        }
    return r2;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
