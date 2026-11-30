/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_iface;

nv_iface *nv_iface_get(void) __asm__("FUN_080967a0");

nv_iface *nv_render_signal(void) __asm__("FUN_08162ea0");
nv_iface *nv_render_signal(void)
{
    return nv_iface_get();
}
