/* asmtree-cflags: -O2 -fomit-frame-pointer -frename-registers */
struct nv_if0 { int x0; };
struct nv_if1 { int x0; };
struct nv_if2 { int x0; };
struct nv_if3 { int x0; };
struct nv_if4 { int x0; };
struct nv_pad { char pad[184]; };
struct nv_iface : nv_if0, nv_if1, nv_if2, nv_if3, nv_pad, nv_if4 {};

nv_iface *nv_iface_get(void) __asm__("FUN_080967a0");

nv_if1 *nv_iface_get1(void) __asm__("FUN_08096720");
nv_if1 *nv_iface_get1(void)
{
    return nv_iface_get();
}

nv_if2 *nv_iface_get2(void) __asm__("FUN_08096740");
nv_if2 *nv_iface_get2(void)
{
    return nv_iface_get();
}

nv_if3 *nv_iface_get3(void) __asm__("FUN_08096760");
nv_if3 *nv_iface_get3(void)
{
    return nv_iface_get();
}

nv_if4 *nv_iface_get4(void) __asm__("FUN_08096780");
nv_if4 *nv_iface_get4(void)
{
    return nv_iface_get();
}
