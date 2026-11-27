/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int obex_l2Flush(void *l) __asm__("FUN_081f3dbc");

int obex_trFlush(void *l) __asm__("FUN_081e6dfc");

int obex_trFlush(void *l)
{
    obex_l2Flush(l);
    return 2;
}
