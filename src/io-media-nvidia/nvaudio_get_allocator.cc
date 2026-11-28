/* asmtree-cflags: -O0 -fomit-frame-pointer */
__asm__("_ZN5allocC1ERKS_ = FUN_08062f68");

struct alloc {
    alloc(const alloc &);
};

struct str {
    alloc a;
    alloc get_allocator() const __asm__("FUN_08062f3c");
};

alloc str::get_allocator() const
{
    return a;
}
