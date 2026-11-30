/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_obj;
extern "C" int atexit(void (*f)(void));
void nv_obj_ctor(nv_obj *o) __asm__("FUN_080be8e0");
void nv_obj_tcf(void) __asm__("FUN_080c2380");

nv_obj *nv_obj_get(void) __asm__("FUN_080bde80");
nv_obj *nv_obj_get(void)
{
    if (!*(char *)0x08380fb8) {
        nv_obj_ctor((nv_obj *)0x08380fc0);
        *(char *)0x08380fb8 = 1;
        atexit(nv_obj_tcf);
    }
    return (nv_obj *)0x08380fc0;
}
