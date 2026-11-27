/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

unsigned short obex_l2Mtu(void *l) __asm__("FUN_081f418c");

unsigned short obex_trMtu(void *l) __asm__("FUN_081e6e14");

unsigned short obex_trMtu(void *l)
{
    return obex_l2Mtu(l) > 0x29b ? 0x29b : obex_l2Mtu(l);
}
