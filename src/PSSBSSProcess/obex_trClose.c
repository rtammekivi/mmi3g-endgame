/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int obex_l2Close(void *l) __asm__("FUN_081f42b0");

int obex_trClose(void *l) __asm__("FUN_081e6eb0");

int obex_trClose(void *l)
{
    return obex_l2Close(l);
}
