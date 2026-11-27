/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: atexit=0x08045b1c */
extern "C" int atexit(void (*fn)(void));

struct NvFs {
    void *vptr;
};

extern NvFs nv_fs_obj __asm__("d_083823a4");
extern char nv_fs_guard __asm__("d_0838239c");

void nv_fs_tcf(void) __asm__("FUN_08171740");

NvFs *nv_fs_get(void) __asm__("FUN_08170040");
NvFs *nv_fs_get(void)
{
    if (__builtin_expect(nv_fs_guard == 0, 0)) {
        *(void **)&nv_fs_obj = (void *)0x082b6978;
        nv_fs_guard = 1;
        atexit(nv_fs_tcf);
    }
    return &nv_fs_obj;
}
