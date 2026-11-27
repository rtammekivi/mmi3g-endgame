/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoRelease=0x08045138 */
int AoRelease(void *p);

void ev_iface_release(void *p) __asm__("FUN_08084980");

void ev_iface_release(void *p)
{
    AoRelease(p);
}
