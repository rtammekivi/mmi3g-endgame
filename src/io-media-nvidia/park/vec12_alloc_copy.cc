/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
template <bool t, int i> struct __default_alloc_template {
    static void *allocate(unsigned n);
    static void deallocate(void *p, unsigned n);
};
}

struct T12 {
    int a[3];
};

typedef std::__default_alloc_template<true, 0> alloc;

struct empty {
};

T12 *uninit_copy12(const T12 *f, const T12 *l, T12 *r, empty) __asm__("FUN_080c4f60");

struct vec12 {
    static T12 *allocate(unsigned n) { return 0 == n ? 0 : (T12 *)alloc::allocate(n * sizeof(T12)); }
    T12 *alloc_copy(unsigned n, const T12 *first, const T12 *last);
};

T12 *vec12::alloc_copy(unsigned n, const T12 *first, const T12 *last)
{
    T12 *result = allocate(n);
    try {
        uninit_copy12(first, last, result, empty());
        return result;
    } catch (...) {
        if (n)
            alloc::deallocate(result, n * sizeof(T12));
        throw;
    }
}

__asm__(".global FUN_080c6ce0\n.set FUN_080c6ce0, _ZN5vec1210alloc_copyEjPK3T12S2_");
