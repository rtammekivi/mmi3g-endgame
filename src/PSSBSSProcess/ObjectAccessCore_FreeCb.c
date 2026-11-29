/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int ObjectAccessCore_FreeCb(void *p) __asm__("FUN_08079c74");

int ObjectAccessCore_FreeCb(void *p)
{
    StarRec_PAL_free(p);
    return 1;
}
