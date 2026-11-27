/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

extern char ha_base_vt __asm__("d_082a689c");
extern char ha_marshal_vt[] __asm__("ha_vt_082b7f4c");
extern char ha_iface_vt[] __asm__("ha_vt_082bef5c");
__asm__(".set ha_vt_082b7f4c, d_082b7eea + 0x62\n\t.set ha_vt_082bef5c, d_082bef52 + 10");

void ha_base_dtor(void **p) __asm__("FUN_08245f00");
void ha_base_dtor(void **p)
{
    *p = &ha_base_vt;
}

void ha_base_deleting_dtor(void **p)
{
    *p = &ha_base_vt;
    _ZdlPv(p);
}

void ha_marshal_dtor(void **p) __asm__("FUN_08245f40");
void ha_marshal_dtor(void **p)
{
    *p = ha_marshal_vt;
}

void ha_iface_dtor(void **p)
{
    *p = ha_iface_vt;
}

void ha_iface_deleting_dtor(void **p)
{
    *p = ha_iface_vt;
    _ZdlPv(p);
}
