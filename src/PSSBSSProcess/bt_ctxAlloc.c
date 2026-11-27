/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *internStarRec_PAL_calloc(int n, int size) __asm__("FUN_08046d14");

void **bt_ctxAlloc(void) __asm__("FUN_081e279c");

void **bt_ctxAlloc(void)
{
    void **c = internStarRec_PAL_calloc(1, 72);

    if (c)
        *c = c;
    return c;
}
