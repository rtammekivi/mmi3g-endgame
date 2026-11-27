/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: atexit=0x08045b1c */
struct nv_static_obj {
    int x[1];
};

extern struct nv_static_obj nv_static_obj __asm__("d_08380ef0");
extern char nv_static_guard __asm__("d_08380ee8");

int atexit(void (*fn)(void));
void nv_static_obj_ctor(struct nv_static_obj *o) __asm__("FUN_080a3680");
void nv_static_obj_tcf(void) __asm__("FUN_080a5400");

struct nv_static_obj *nv_static_get(void) __asm__("FUN_080a3400");

struct nv_static_obj *nv_static_get(void)
{
    if (__builtin_expect(nv_static_guard == 0, 0)) {
        nv_static_obj_ctor(&nv_static_obj);
        nv_static_guard = 1;
        atexit(nv_static_obj_tcf);
    }
    return &nv_static_obj;
}
