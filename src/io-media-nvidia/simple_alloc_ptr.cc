/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
namespace std {
template <bool t, int i> struct __default_alloc_template {
    static void *allocate(unsigned n);
};
}

void **vec_ptr_allocate(unsigned n) __asm__("FUN_080c2e60");

void **vec_ptr_allocate(unsigned n)
{
    return 0 == n ? 0 : (void **)std::__default_alloc_template<true, 0>::allocate(n * sizeof(void *));
}
