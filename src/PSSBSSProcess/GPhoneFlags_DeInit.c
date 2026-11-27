/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");

int GPhoneFlags_DeInit(unsigned char *f)
{
    StarRec_PAL_memset(f, 0, 4);
    return 0;
}
