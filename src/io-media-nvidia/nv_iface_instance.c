/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: atexit=0x08045b1c */
int atexit(void (*fn)(void));
void nv_iface_ctor(char *obj) __asm__("FUN_080970a0");
void nv_iface_tcf(void) __asm__("FUN_080a0d80");

#define NV_IFACE ((char *)0x0838099c)
#define NV_IFACE_GUARD ((char *)0x08380994)

char *nv_iface_get(void) __asm__("FUN_080967a0");
char *nv_iface_get(void)
{
    if (*NV_IFACE_GUARD == 0) {
        nv_iface_ctor(NV_IFACE);
        *NV_IFACE_GUARD = 1;
        atexit(nv_iface_tcf);
    }
    return NV_IFACE;
}
