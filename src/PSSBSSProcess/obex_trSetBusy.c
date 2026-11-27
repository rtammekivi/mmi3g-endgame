/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

void obex_trSetBusy(unsigned char *p) __asm__("FUN_081e6ec4");

void obex_trSetBusy(unsigned char *p)
{
    p[-4] |= 1;
}
